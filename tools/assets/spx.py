"""Disassemble and assemble the game's scripts (#SPX bytecode), byte for byte.

Character actions and other game logic run as bytecode on a small virtual machine in the game
(run_script_vm_thread, 0x0014A7C0). Its instruction set comes straight from the decompiled
handlers; this tool turns every .spx file into readable text and back into the identical bytes.

File layout:
  0x00  "#SPX ver 0.01", NUL-padded to 16 bytes
  0x10  u32 entry-table offset (0x20), u32 code offset (0x20 + 4n), u32 entry count n, u32 0
  0x20  n entry points: offsets into the code, or -1 for none
  code  bytecode to the end of the file (some files end with strings or tables)

The machine: 16 word registers r0-r15 and 16 float registers f0-f15 (two banks of the same
0x80-byte context). r8 holds the code's address, r9 the program counter, r10 the restart point,
r11 the stack pointer (the stack grows down from r15). Jumps and calls take code offsets.

Instructions: one opcode byte (high nibble = page, low nibble = slot of that page; pages are
overlapping windows onto one list of 84 handlers, so most instructions have several encodings;
the game's scripts use the highest one, which is the plain mnemonic here) followed by operand
tokens. A token's first byte has a mode (high nibble) and a register (low nibble):

  mode 0  rN                 1  8-bit immediate      2  16-bit immediate   3  32-bit immediate
  mode 4  [rN]               5  [rN + s8]            6  [rN + s16]         7  [rN + rM] (one byte)
  mode 8-15: no data, value 0 (written ?XY)

Mnemonics (operands in the order the handler reads them; arithmetic is "op source, target"):
  mov clr movf clrf onef itof ftoi push pushf pop popf inc decb add sub mul div mod neg pow
  incf decf addf subf mulf divf modf negf powf sqrtf and or xor not sin cos tan asin acos atan
  atan2 cmpgt test cmpgtf testf shl shr sar rol ror (result-producing tests leave r0)
  jmp jnz jz call callnz callz ret retto retnz retz jpopnz jpopz   control flow
  setrestart spawn spawnp exec execp yield wait restart end stopall  threads
  cmd rN  run game command number rN (the game's command table for this kind of script)
  routetest routewait globalaction setglobal                       four special commands

The compiler's idioms, which the disassembly annotates:
  push args... ; mov N, r2 ; cmd r2 ; add 4*args, r11      game command N
  mov L, r2 ; call r2                                       call the code at label L

Text syntax (what `disasm` writes and `asm` reads):
  .entry K LABEL | -1 | 0xOFFSET     entry point K
  LABEL:                             a code offset (L_XXXX = offset XXXX)
  mnemonic op, op                    an instruction; mnemonic.XX forces opcode byte XX
  5  -3  0x7F:32                     immediate, smallest width unless :16 / :32 is given
  1.0  -0.5                          float immediate (32-bit)
  L_0123:16                          a label as an immediate (always with its width)
  [r3]  [r3+5]  [r3-300]  [r3+r4]    memory operands (+5:16 forces the 16-bit form)
  |N                                 nonzero unused low nibble of a token (kept for exactness)
  .byte 0x01 0x02 ...  .ascii "text\\0"   data
  ; ...                              comment

Code and data share the code area. The disassembler decodes from the start and from every
entry point and jump target; bytes that cannot be code (invalid opcodes, encodings the compiler
never emits, truncated operands) start a data region running back to the last instruction that
ends a block, and on to the next known code. Either way the bytes come back identical.

Editing: instructions can be changed, added or removed; labels move with the code. Code offsets
that scripts pass to game commands as plain numbers are not recognised yet, so moving code those
point at breaks them; same-size edits are always safe.

Usage:
  python3 tools/assets/spx.py disasm <file.spx> [<out.txt>] [--table character|system|none]
  python3 tools/assets/spx.py asm    <file.txt> <out.spx>
  python3 tools/assets/spx.py verify [files or directories ...]   (default assets/; round trip)
  python3 tools/assets/spx.py stats  [files or directories ...]
  python3 tools/assets/spx.py usage  [files or directories ...] [--numbers 9,232] [--table T] [--json]
        how scripts call each game command: calls, files, argument counts, whether the result
        is used, handlers in both tables, example code
  python3 tools/assets/spx.py check-names    validate tools/assets/spx_command_names.json
  python3 tools/assets/spx.py commands [--elf assets/disc/SLUS_209.98]
        writes tools/assets/spx_commands.json: each command number's handler in the game's
        two command tables, with the project's current name for it (accepted functions'
        names first, then the function ledger's). Names in tools/assets/spx_command_names.json
        (kept by hand; docs/ASSETS.md, "Scripts") take precedence in the disassembly.
"""
from __future__ import annotations

import argparse
import collections
import csv
import json
import re
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ASSETS = ROOT / "assets"
COMMANDS = Path(__file__).resolve().parent / "spx_commands.json"
NAMES = Path(__file__).resolve().parent / "spx_command_names.json"   # hand-kept; wins over COMMANDS
VERSION = b"#SPX ver 0.01\0\0\0"

# opcode byte -> (mnemonic, operand kinds). Kinds: w word source, f float source, d word target,
# D float target, j code offset.
OPCODES = {
    0x00: ("nop", ""), 0x01: ("mov", "w d"), 0x02: ("clr", "d"), 0x03: ("movf", "f D"),
    0x04: ("clrf", "D"), 0x05: ("onef", "D"), 0x06: ("itof", "w D"), 0x07: ("ftoi", "f d"),
    0x08: ("push", "w"), 0x09: ("pushf", "f"), 0x0A: ("pop", "d"), 0x0B: ("popf", "D"),
    0x0C: ("inc", "d"), 0x0D: ("decb", "d"), 0x0E: ("add", "w d"), 0x0F: ("sub", "w d"),
    0x10: ("inc", "d"), 0x11: ("decb", "d"), 0x12: ("add", "w d"), 0x13: ("sub", "w d"),
    0x14: ("mul", "w d"), 0x15: ("div", "w d"), 0x16: ("mod", "w d"), 0x17: ("neg", "d"),
    0x18: ("pow", "w d"), 0x1C: ("incf", "D"), 0x1D: ("decf", "D"), 0x1E: ("addf", "f D"),
    0x1F: ("subf", "f D"), 0x20: ("incf", "D"), 0x21: ("decf", "D"), 0x22: ("addf", "f D"),
    0x23: ("subf", "f D"), 0x24: ("mulf", "f D"), 0x25: ("divf", "f D"), 0x26: ("modf", "f D"),
    0x27: ("negf", "D"), 0x28: ("powf", "f D"), 0x29: ("sqrtf", "D"), 0x2C: ("and", "w d"),
    0x2D: ("or", "w d"), 0x2E: ("xor", "w d"), 0x2F: ("not", "d"), 0x30: ("and", "w d"),
    0x31: ("or", "w d"), 0x32: ("xor", "w d"), 0x33: ("not", "d"), 0x34: ("sin", "w D"),
    0x35: ("cos", "w D"), 0x36: ("tan", "w D"), 0x37: ("asin", "f d"), 0x38: ("acos", "f d"),
    0x39: ("atan", "f d"), 0x3A: ("atan2", "f f"), 0x3C: ("cmpgt", "w w"), 0x3D: ("test", "w"),
    0x3E: ("cmpgtf", "f f"), 0x3F: ("testf", "f"), 0x40: ("sin", "w D"), 0x41: ("cos", "w D"),
    0x42: ("tan", "w D"), 0x43: ("asin", "f d"), 0x44: ("acos", "f d"), 0x45: ("atan", "f d"),
    0x46: ("atan2", "f f"), 0x48: ("cmpgt", "w w"), 0x49: ("test", "w"), 0x4A: ("cmpgtf", "f f"),
    0x4B: ("testf", "f"), 0x4C: ("shl", "w d"), 0x4D: ("shr", "w d"), 0x4E: ("sar", "w d"),
    0x4F: ("rol", "w d"), 0x50: ("cmpgt", "w w"), 0x51: ("test", "w"), 0x52: ("cmpgtf", "f f"),
    0x53: ("testf", "f"), 0x54: ("shl", "w d"), 0x55: ("shr", "w d"), 0x56: ("sar", "w d"),
    0x57: ("rol", "w d"), 0x58: ("ror", "w d"), 0x5C: ("jmp", "j"), 0x5D: ("jnz", "w j"),
    0x5E: ("jz", "w j"), 0x5F: ("call", "j"), 0x60: ("shl", "w d"), 0x61: ("shr", "w d"),
    0x62: ("sar", "w d"), 0x63: ("rol", "w d"), 0x64: ("ror", "w d"), 0x68: ("jmp", "j"),
    0x69: ("jnz", "w j"), 0x6A: ("jz", "w j"), 0x6B: ("call", "j"), 0x6C: ("callnz", "w j"),
    0x6D: ("callz", "w j"), 0x6E: ("ret", ""), 0x6F: ("retto", "w"), 0x70: ("jmp", "j"),
    0x71: ("jnz", "w j"), 0x72: ("jz", "w j"), 0x73: ("call", "j"), 0x74: ("callnz", "w j"),
    0x75: ("callz", "w j"), 0x76: ("ret", ""), 0x77: ("retto", "w"), 0x78: ("retnz", "w"),
    0x79: ("jpopnz", "w j"), 0x7A: ("retz", "w"), 0x7B: ("jpopz", "w j"), 0x7C: ("setrestart", "j"),
    0x7D: ("spawn", "j"), 0x7E: ("yield", ""), 0x7F: ("wait", "w"), 0x80: ("cmd", "w"),
    0x83: ("routetest", ""), 0x84: ("routewait", ""), 0x85: ("globalaction", ""),
    0x86: ("setglobal", ""), 0x90: ("setrestart", "j"), 0x91: ("spawn", "j"), 0x92: ("yield", ""),
    0x93: ("wait", "w"), 0x94: ("restart", ""), 0x95: ("end", ""), 0x96: ("exec", "j"),
    0x97: ("stopall", ""), 0x98: ("spawnp", "j w"), 0x99: ("execp", "j w"),
}
CANONICAL = {}
for _op, (_mn, _) in sorted(OPCODES.items()):
    CANONICAL[_mn] = _op                       # the highest encoding: the one the compiler emits
BLOCK_END = {"jmp", "ret", "retto", "end", "restart", "exec", "execp", "stopall"}
TOKEN_SIZE = {0: 1, 1: 2, 2: 3, 3: 5, 4: 1, 5: 2, 6: 3, 7: 2}


class SpxError(Exception):
    pass


# ------------------------------------------------------------------ file
@dataclass
class Spx:
    entries: list[int]          # code offsets, -1 = none
    code: bytes


def parse(d: bytes) -> Spx:
    if d[:16] != VERSION:
        raise SpxError("not a #SPX ver 0.01 file")
    table, code, n, zero = struct.unpack_from("<4I", d, 0x10)
    if table != 0x20 or code != 0x20 + 4 * n or zero != 0:
        raise SpxError(f"unexpected header: table 0x{table:X}, code 0x{code:X}, {n} entries")
    return Spx(list(struct.unpack_from(f"<{n}i", d, 0x20)), d[code:])


def build(s: Spx) -> bytes:
    n = len(s.entries)
    return VERSION + struct.pack("<4I", 0x20, 0x20 + 4 * n, n, 0) + struct.pack(f"<{n}i", *s.entries) + s.code


# ------------------------------------------------------------------ decoding
@dataclass
class Token:
    mode: int
    reg: int
    imm: int | None = None      # immediates and memory offsets
    reg2: int | None = None     # mode 7 index register
    low: int = 0                # unused low nibble (immediates: of the first byte; mode 7: of the second)
    raw: bytes = b""


@dataclass
class Insn:
    at: int
    size: int
    op: int
    tokens: list[Token]

    @property
    def mnemonic(self) -> str:
        return OPCODES[self.op][0]

    @property
    def kinds(self) -> list[str]:
        return OPCODES[self.op][1].split()


def read_token(c: bytes, o: int) -> Token:
    t = c[o]
    mode, reg = t >> 4, t & 0xF
    n = TOKEN_SIZE.get(mode, 1)
    if o + n > len(c):
        raise SpxError("operand runs past the end")
    raw = c[o:o + n]
    if mode == 1:
        return Token(1, 0, struct.unpack_from("<b", c, o + 1)[0], low=reg, raw=raw)
    if mode == 2:
        return Token(2, 0, struct.unpack_from("<h", c, o + 1)[0], low=reg, raw=raw)
    if mode == 3:
        return Token(3, 0, struct.unpack_from("<i", c, o + 1)[0], low=reg, raw=raw)
    if mode == 5:
        return Token(5, reg, struct.unpack_from("<b", c, o + 1)[0], raw=raw)
    if mode == 6:
        return Token(6, reg, struct.unpack_from("<h", c, o + 1)[0], raw=raw)
    if mode == 7:
        return Token(7, reg, reg2=c[o + 1] >> 4, low=c[o + 1] & 0xF, raw=raw)
    return Token(mode, reg, raw=raw)


def decode(c: bytes, o: int) -> Insn:
    op = c[o]
    if op not in OPCODES:
        raise SpxError(f"invalid opcode 0x{op:02X}")
    q, toks = o + 1, []
    for _ in OPCODES[op][1].split():
        if q >= len(c):
            raise SpxError("operand runs past the end")
        t = read_token(c, q)
        toks.append(t)
        q += len(t.raw)
    return Insn(o, q - o, op, toks)


def plausible(i: Insn) -> bool:
    """Whether the compiler could have emitted this (its encoding, no data-only token modes)."""
    return CANONICAL[i.mnemonic] == i.op and all(t.mode < 8 for t in i.tokens)


def code_target(prev: Insn | None, i: Insn, k: int) -> int | None:
    """The code offset an instruction's jump operand k names, if known statically."""
    t = i.tokens[k]
    if t.mode in (1, 2, 3):
        return t.imm
    if t.mode == 0 and prev is not None and prev.mnemonic == "mov" and prev.tokens[1].mode == 0 \
            and prev.tokens[1].reg == t.reg and prev.tokens[0].mode in (1, 2, 3):
        return prev.tokens[0].imm
    return None


@dataclass
class Layout:
    insns: dict[int, Insn] = field(default_factory=dict)   # by offset
    data: list[tuple[int, int]] = field(default_factory=list)   # [start, end)
    targets: set[int] = field(default_factory=set)


def layout(s: Spx) -> Layout:
    """Split the code area into instructions and data (see the module notes)."""
    c = s.code
    anchors = {e for e in s.entries if 0 <= e < len(c)} | {0}
    while True:
        lay = Layout()
        o, block_start = 0, 0       # block_start: just after the last block-ending instruction
        pending: list[Insn] = []    # instructions since block_start (may turn out to be data)
        stops = sorted(anchors)

        def next_anchor(after: int) -> int:
            for a in stops:
                if a > after:
                    return a
            return len(c)

        while o < len(c):
            try:
                i = decode(c, o)
                ok = plausible(i) and not any(o < a < o + i.size for a in anchors)
            except SpxError:
                ok = False
            if ok:
                pending.append(i)
                o += i.size
                if i.mnemonic in BLOCK_END:
                    for p in pending:
                        lay.insns[p.at] = p
                    pending, block_start = [], o
                continue
            # data: from the end of the last block (or the last anchor after it) to the next anchor
            start = max([block_start] + [a for a in anchors if block_start <= a <= o])
            for p in pending:
                if p.at < start:
                    lay.insns[p.at] = p
            end = next_anchor(o)
            lay.data.append((start, end))
            pending, o, block_start = [], end, end
        for p in pending:
            lay.insns[p.at] = p
        prev = None
        for at in sorted(lay.insns):
            i = lay.insns[at]
            for k, kind in enumerate(i.kinds):
                if kind == "j":
                    t = code_target(prev, i, k)
                    if t is not None and 0 <= t < len(c):
                        lay.targets.add(t)
            prev = i
        new = {t for t in lay.targets if t not in lay.insns} - anchors
        if not new:
            return lay
        anchors |= new


# ------------------------------------------------------------------ text out
def label(o: int) -> str:
    return f"L_{o:04X}"


def float_text(bits: int) -> str | None:
    raw = struct.pack("<i", bits)
    v = struct.unpack("<f", raw)[0]
    if v != v or v in (float("inf"), float("-inf")):
        return None
    for p in range(1, 10):
        s = f"{v:.{p}g}"
        if struct.pack("<f", float(s)) == raw:
            if not any(ch in s for ch in ".en"):
                s += ".0"
            return s
    return None


def imm_text(v: int, mode: int) -> str:
    need = 1 if -128 <= v < 128 else 2 if -32768 <= v < 32768 else 3
    return str(v) if need == mode else f"{v}:{(8, 16, 32)[mode - 1]}"


def token_text(t: Token, kind: str, target: str | None) -> str:
    reg = "f" if kind in "fD" else "r"
    low = f"|{t.low}" if t.low else ""
    if t.mode == 0:
        return f"{reg}{t.reg}"
    if t.mode in (1, 2, 3):
        if target is not None:
            return f"{target}:{(8, 16, 32)[t.mode - 1]}{low}"
        if kind == "f" and t.mode == 3:
            ft = float_text(t.imm)
            if ft is not None:
                return ft + low
        return imm_text(t.imm, t.mode) + low
    if t.mode == 4:
        return f"[{reg}{t.reg}]"
    if t.mode in (5, 6):
        need = 5 if -128 <= t.imm < 128 else 6
        width = "" if need == t.mode else ":16"
        return f"[{reg}{t.reg}{t.imm:+d}{width}]"
    if t.mode == 7:
        return f"[{reg}{t.reg}+{reg}{t.reg2}{low}]"
    return f"?{t.raw[0]:02X}"


def data_lines(b: bytes) -> list[str]:
    out, i = [], 0
    while i < len(b):
        j = i
        while j < len(b) and 32 <= b[j] < 127:
            j += 1
        if j - i >= 3 and j < len(b) and b[j] == 0:     # a NUL-terminated string
            k = j
            while k < len(b) and b[k] == 0 and k - j < 4:
                k += 1
            text = b[i:j].decode("ascii").replace("\\", "\\\\").replace('"', '\\"')
            out.append(f'    .ascii "{text}' + "\\0" * (k - j) + '"')
            i = k
            continue
        j = i + 1
        while j < len(b) and j - i < 16 and not (32 <= b[j] < 127 and b[j:j + 4].isascii()
                                                     and all(32 <= x < 127 for x in b[j:j + 3])):
            j += 1
        out.append("    .byte " + " ".join(f"0x{x:02X}" for x in b[i:j]))
        i = j
    return out


def load_commands() -> dict:
    """spx_commands.json, with names (and notes) from spx_command_names.json laid over it."""
    out = json.loads(COMMANDS.read_text(encoding="utf-8")) if COMMANDS.exists() else {}
    if NAMES.exists():
        for table, entries in json.loads(NAMES.read_text(encoding="utf-8")).items():
            if table in out and isinstance(entries, dict):
                for n, e in entries.items():
                    if n in out[table]["commands"] and e.get("name"):
                        out[table]["commands"][n] = {**out[table]["commands"][n], **e}
    return out


def guess_table(used: set[int], commands: dict) -> tuple[str | None, str]:
    """The command table a script's command numbers fit, if exactly one does."""
    fits = [t for t in ("character", "system") if t in commands
            and all(str(n) in commands[t]["commands"] for n in used)]
    if len(fits) == 1:
        return fits[0], "the only table all its command numbers fit"
    if fits:
        return None, "its command numbers fit both tables; choose one with --table"
    return None, "no table holds all its command numbers (some pages are filled while the game runs)"


def disassemble(d: bytes, path: Path | None = None, table: str = "auto") -> str:
    s = parse(d)
    lay = layout(s)
    c = s.code
    commands = load_commands()
    order = sorted(lay.insns)
    # command numbers, for the comments
    cmd_numbers, prev = {}, None
    for at in order:
        i = lay.insns[at]
        if i.mnemonic == "cmd" and prev is not None:
            n = code_target(prev, i, 0)
            if n is not None:
                cmd_numbers[at] = n
        prev = i
    why = "chosen with --table"
    if table == "auto":
        table, why = guess_table(set(cmd_numbers.values()), commands)
    names = commands.get(table, {}).get("commands", {}) if table and table != "none" else {}
    labels = {e for e in s.entries if 0 <= e < len(c) and e in lay.insns} | \
             {t for t in lay.targets if t in lay.insns}
    data_starts = {a: b for a, b in lay.data}
    out = [f"; {path.as_posix() if path else 'script'}: {len(c):,} bytes of code, "
           f"{len(s.entries)} entry slot(s); tools/assets/spx.py",
           f"; command table: {table or 'unknown'} ({why})",
           ".spx"]
    for k, e in enumerate(s.entries):
        if e == -1:
            out.append(f".entry {k} -1")
        else:
            out.append(f".entry {k} {label(e) if e in labels else f'0x{e:X}'}")
    o, prev = 0, None
    while o < len(c):
        if o in data_starts:
            end = data_starts[o]
            out.append(f"{label(o)}:  ; data")
            out += data_lines(c[o:end])
            o, prev = end, None
            continue
        i = lay.insns[o]
        if o in labels:
            out.append(f"{label(o)}:")
        ops = []
        for k, (t, kind) in enumerate(zip(i.tokens, i.kinds)):
            tgt = None
            if kind == "j" and t.mode in (1, 2, 3) and t.imm in labels:
                tgt = label(t.imm)
            ops.append(token_text(t, kind, tgt))
        # a mov feeding the next instruction's jump operand names a label
        nxt = lay.insns.get(o + i.size)
        if i.mnemonic == "mov" and nxt is not None and i.tokens[0].mode in (1, 2, 3) and i.tokens[1].mode == 0:
            for k, kind in enumerate(nxt.kinds):
                if kind == "j" and nxt.tokens[k].mode == 0 and nxt.tokens[k].reg == i.tokens[1].reg \
                        and i.tokens[0].imm in labels:
                    ops[0] = token_text(i.tokens[0], "w", label(i.tokens[0].imm))
        mn = i.mnemonic if CANONICAL[i.mnemonic] == i.op else f"{i.mnemonic}.{i.op:02X}"
        line = f"    {mn} {', '.join(ops)}".rstrip()
        if o in cmd_numbers:
            n = cmd_numbers[o]
            entry = names.get(str(n))
            line = f"{line:40} ; command {n}" + (f": {entry['name']}" if entry else "") + \
                (f" ({entry['args']})" if entry and entry.get("args") else "")
        out.append(line)
        o += i.size
        prev = i
    return "\n".join(out) + "\n"


# ------------------------------------------------------------------ text in
REG = re.compile(r"[rf](\d+)$")
IMM = re.compile(r"(-?(?:0x[0-9a-fA-F]+|\d+))(?::(8|16|32))?$")


def parse_low(s: str) -> tuple[str, int]:
    if "|" in s:
        s, low = s.rsplit("|", 1)
        return s, int(low, 0)
    return s, 0


def encode_token(s: str, kind: str, labels: dict[str, int] | None) -> bytes:
    """Bytes of one operand. With labels None (first pass), labels encode as 0 at their width."""
    s = s.strip()
    if s.startswith("?"):
        return bytes((int(s[1:], 16),))
    if s.startswith("["):
        body = s[1:-1]
        body, low = parse_low(body)
        m = re.fullmatch(r"[rf](\d+)\+[rf](\d+)", body)
        if m:
            return bytes((0x70 | int(m.group(1)), int(m.group(2)) << 4 | low))
        m = re.fullmatch(r"[rf](\d+)(?:([+-]\d+)(:16)?)?", body)
        if not m:
            raise SpxError(f"bad memory operand {s}")
        reg = int(m.group(1))
        if m.group(2) is None:
            return bytes((0x40 | reg,))
        off = int(m.group(2))
        if -128 <= off < 128 and not m.group(3):
            return bytes((0x50 | reg,)) + struct.pack("<b", off)
        return bytes((0x60 | reg,)) + struct.pack("<h", off)
    s, low = parse_low(s)
    m = REG.match(s)
    if m:
        return bytes((int(m.group(1)),))
    m = re.fullmatch(r"(L_[0-9A-Fa-f]+|[A-Za-z_]\w*):(8|16|32)", s)
    if m and not IMM.match(s):
        if labels is None:
            value = 0
        elif m.group(1) in labels:
            value = labels[m.group(1)]
        else:
            raise SpxError(f"unknown label {m.group(1)}")
        width = int(m.group(2))
        return imm_bytes(value, {8: 1, 16: 2, 32: 3}[width], low)
    if kind == "f" and re.fullmatch(r"-?(\d+\.\d*|\d*\.\d+|\d+)(e[+-]?\d+)?|-?\d+e[+-]?\d+", s) and \
            any(ch in s for ch in ".e"):
        return bytes((0x30 | low,)) + struct.pack("<f", float(s))
    m = IMM.match(s)
    if not m:
        if re.fullmatch(r"-?[\d.]+(e[+-]?\d+)?", s):
            raise SpxError(f"{s}: float literals only go in float operands (pushf, movf, ...)")
        raise SpxError(f"bad operand {s}")
    v = int(m.group(1), 0)
    if m.group(2):
        mode = {"8": 1, "16": 2, "32": 3}[m.group(2)]
    else:
        mode = 1 if -128 <= v < 128 else 2 if -32768 <= v < 32768 else 3
    return imm_bytes(v, mode, low)


def imm_bytes(v: int, mode: int, low: int) -> bytes:
    fmt = {1: "<b", 2: "<h", 3: "<i"}[mode]
    if mode == 3 and v >= 1 << 31:
        v -= 1 << 32
    return bytes(((mode << 4) | low,)) + struct.pack(fmt, v)


def split_operands(s: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch == "[":
            depth += 1
        elif ch == "]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return [x.strip() for x in out]


def unescape(s: str) -> bytes:
    out, i = bytearray(), 0
    while i < len(s):
        ch = s[i]
        if ch == "\\":
            nx = s[i + 1]
            if nx == "x":
                out.append(int(s[i + 2:i + 4], 16))
                i += 4
                continue
            out.append({"0": 0, "n": 10, "t": 9, "\\": 92, '"': 34}[nx])
            i += 2
            continue
        out += ch.encode("latin-1")
        i += 1
    return bytes(out)


def strip_comment(line: str) -> str:
    out, quoted = "", False
    for i, ch in enumerate(line):
        if ch == '"' and (i == 0 or line[i - 1] != "\\"):
            quoted = not quoted
        if ch == ";" and not quoted:
            break
        out += ch
    return out.strip()


def assemble(text: str) -> bytes:
    entries: dict[int, str] = {}
    items: list[tuple[str, object]] = []      # ("label", name) | ("insn", (op, [ops])) | ("data", bytes)
    for n, raw in enumerate(text.splitlines(), 1):
        line = strip_comment(raw)
        if not line or line == ".spx":
            continue
        try:
            if line.startswith(".entry"):
                _, k, v = line.split()
                entries[int(k)] = v
            elif line.endswith(":") and " " not in line:
                items.append(("label", line[:-1]))
            elif line.startswith(".byte"):
                items.append(("data", bytes(int(x, 0) for x in line.split()[1:])))
            elif line.startswith(".ascii"):
                items.append(("data", unescape(line[line.index('"') + 1:line.rindex('"')])))
            else:
                mn, _, rest = line.partition(" ")
                if "." in mn:
                    mn, forced = mn.split(".")
                    op = int(forced, 16)
                    if OPCODES.get(op, (None,))[0] != mn:
                        raise SpxError(f"opcode 0x{op:02X} is not {mn}")
                elif mn in CANONICAL:
                    op = CANONICAL[mn]
                else:
                    raise SpxError(f"unknown instruction {mn}")
                ops = split_operands(rest)
                kinds = OPCODES[op][1].split()
                if len(ops) != len(kinds):
                    raise SpxError(f"{mn} takes {len(kinds)} operand(s), got {len(ops)}")
                for o, k in zip(ops, kinds):
                    encode_token(o, k, None)            # syntax errors carry their line
                items.append(("insn", (op, ops, n, raw.strip())))
        except (SpxError, ValueError, KeyError, IndexError) as e:
            raise SpxError(f"line {n}: {e}: {raw.strip()}") from None

    def emit(labels: dict[str, int] | None) -> tuple[bytes, dict[str, int]]:
        out, found = bytearray(), {}
        for kind, v in items:
            if kind == "label":
                found[v] = len(out)
            elif kind == "data":
                out += v
            else:
                op, ops, n, raw = v
                out.append(op)
                for s, k in zip(ops, OPCODES[op][1].split()):
                    try:
                        out += encode_token(s, k, labels)
                    except SpxError as e:
                        raise SpxError(f"line {n}: {e}: {raw}") from None
        return bytes(out), found

    _, labels = emit(None)
    code, _ = emit(labels)
    n = max(entries) + 1 if entries else 0
    values = []
    for k in range(n):
        v = entries.get(k, "-1")
        try:
            values.append(-1 if v == "-1" else labels[v] if v in labels else int(v, 0))
        except ValueError:
            raise SpxError(f".entry {k}: unknown label {v}") from None
    return build(Spx(values, code))


# ------------------------------------------------------------------ commands
def cmd_commands(args) -> None:
    elf = Path(args.elf).read_bytes()
    phoff, = struct.unpack_from("<I", elf, 0x1C)
    count, = struct.unpack_from("<H", elf, 0x2C)
    segs = [struct.unpack_from("<6I", elf, phoff + 32 * i) for i in range(count)]

    def word(va: int) -> int | None:
        for typ, off, vaddr, _, filesz, _ in segs:
            if typ == 1 and vaddr <= va < vaddr + filesz - 3:
                return struct.unpack_from("<I", elf, off + va - vaddr)[0]
        return None

    names = {}
    # the project's function ledger, or the public repository's function map
    for table in (ROOT / "progress/SLUS_209.98-functions.csv", ROOT / "config/functions.csv"):
        if table.exists():
            with table.open(newline="", encoding="utf-8") as f:
                rows = csv.reader(f)
                header = [re.sub(r"^[^a-z_]+", "", h) for h in next(rows)]   # tolerate mangled BOMs
                a, n = header.index("address"), header.index("name")
                for r in rows:
                    names[int(r[a], 16)] = r[n]
    plan = ROOT / "tools/incremental_build/accepted_exact.json"
    if plan.exists():
        for fn in json.loads(plan.read_text(encoding="utf-8"))["functions"]:
            names[int(fn["address"], 16)] = fn["name"]
    out = {}
    # the page tables installed by register_character_action_script_thread (0x00236830) and by
    # the three other systems that start scripts (0x002A94B0, 0x00306620, 0x00306F70)
    for table, at, pages in (("character", 0x0044A120, 31), ("system", 0x00454680, 19)):
        cmds = {}
        for page in range(pages):
            p = word(at + 4 * page)
            if not p:
                continue
            for slot in range(16):
                h = word(p + 4 * slot)
                if h:
                    cmds[str(page * 16 + slot)] = {"handler": f"0x{h:08X}",
                                                   "name": names.get(h, f"FUN_{h:08x}")}
        out[table] = {"page_table": f"0x{at:08X}", "commands": cmds}
    note = ("Command number N runs handler page_table[N >> 4][N & 15]. Pages the game fills while "
            "running are missing. Names are the project's current names for the handlers.")
    COMMANDS.write_text(json.dumps({"note": note, **out}, indent=1) + "\n", encoding="utf-8")
    print(f"{COMMANDS}: " + ", ".join(f"{t} {len(v['commands'])} commands" for t, v in out.items()))


# ------------------------------------------------------------------ commands line
def spx_files(paths: list[Path]):
    for p in paths:
        yield from (sorted(p.rglob("*.spx")) if p.is_dir() else [p])


def cmd_disasm(args) -> None:
    src = Path(args.file)
    text = disassemble(src.read_bytes(), src, args.table)
    if args.out:
        Path(args.out).write_text(text, encoding="utf-8")
        print(f"{args.out}: {text.count(chr(10)):,} lines")
    else:
        sys.stdout.write(text)


def cmd_asm(args) -> None:
    data = assemble(Path(args.file).read_text(encoding="utf-8"))
    Path(args.out).write_bytes(data)
    print(f"{args.out}: {len(data):,} bytes")


def cmd_verify(args) -> None:
    files = list(spx_files([Path(p) for p in args.paths] or [ASSETS]))
    bad = 0
    for f in files:
        d = f.read_bytes()
        try:
            ok = assemble(disassemble(d, f)) == d
        except SpxError as e:
            ok = False
            print(f"{f}: {e}")
        if not ok:
            bad += 1
            print(f"{f}: DOES NOT round-trip")
    print(f"{len(files) - bad}/{len(files)} scripts disassemble and assemble back byte-identically")
    if bad:
        sys.exit(1)


def calls(files: list[Path]):
    """Every game command call: (file, table guess, number, argument count, instructions around it)."""
    commands = load_commands()
    for f in files:
        s = parse(f.read_bytes())
        lay = layout(s)
        order = sorted(lay.insns)
        found = []
        for k, at in enumerate(order):
            i = lay.insns[at]
            if i.mnemonic == "cmd" and k > 0:
                n = code_target(lay.insns[order[k - 1]], i, 0)
                if n is not None:
                    found.append((k, n))
        table, _ = guess_table({n for _, n in found}, commands)
        for k, n in found:
            after = [lay.insns[a] for a in order[k + 1:k + 3]]
            argc = 0
            if after and after[0].mnemonic == "add" and after[0].tokens[1].mode == 0 \
                    and after[0].tokens[1].reg == 11 and after[0].tokens[0].mode in (1, 2, 3):
                argc = after[0].tokens[0].imm // 4
                after = after[1:]
            yield f, table or "both", n, argc, [lay.insns[a] for a in order[max(0, k - 2 - argc):k + 1]], after


def show_path(f: Path) -> Path:
    try:
        return f.absolute().relative_to(ROOT)
    except ValueError:
        return f


def insn_text(i: Insn) -> str:
    return f"{i.mnemonic} " + ", ".join(token_text(t, k, None) for t, k in zip(i.tokens, i.kinds))


def cmd_usage(args) -> None:
    files = list(spx_files([Path(p) for p in args.paths] or [ASSETS]))
    want = {int(x) for x in args.numbers.split(",")} if args.numbers else None
    stats: dict = {}
    for f, table, n, argc, before, after in calls(files):
        if want is not None and n not in want:
            continue
        if args.table and table not in (args.table, "both"):
            continue
        e = stats.setdefault(n, {"calls": 0, "files": set(), "tables": collections.Counter(),
                                 "args": collections.Counter(), "result_used": 0, "float_result_used": 0,
                                 "examples": []})
        e["calls"] += 1
        f = show_path(f)
        e["files"].add(f.as_posix())
        e["tables"][table] += 1
        e["args"][argc] += 1
        nxt = list(zip(after[0].tokens, after[0].kinds)) if after else []
        if any(k == "w" and t.mode == 0 and t.reg == 0 for t, k in nxt):
            e["result_used"] += 1          # the next instruction reads r0, where commands leave a result
        if any(k == "f" and t.mode == 0 and t.reg == 0 for t, k in nxt):
            e["float_result_used"] += 1    # ... or f0
        if len(e["examples"]) < 3 and f.as_posix() not in {x["file"] for x in e["examples"]}:
            e["examples"].append({"file": f.as_posix(), "code": [insn_text(i) for i in before + after]})
    commands = load_commands()
    out = {}
    for n in sorted(stats):
        e = stats[n]
        names = {t: commands[t]["commands"].get(str(n), {}) for t in ("character", "system") if t in commands}
        out[str(n)] = {"calls": e["calls"], "files": len(e["files"]), "tables": dict(e["tables"]),
                       "args": {str(k): v for k, v in sorted(e["args"].items())},
                       "result_used": e["result_used"], "float_result_used": e["float_result_used"],
                       "handlers": names, "examples": e["examples"]}
    if args.json:
        print(json.dumps(out, indent=1))
        return
    for n, e in out.items():
        hs = "; ".join(f"{t} {h.get('handler', '-')} {h.get('name', '')}" for t, h in e["handlers"].items())
        print(f"command {n}: {e['calls']:,} calls in {e['files']} files, args {e['args']}, "
              f"result used {e['result_used']} (f0: {e['float_result_used']})  [{hs}]")
        for x in e["examples"][:1]:
            print("    " + " ; ".join(x["code"]) + f"    ({x['file']})")


def cmd_check_names(args) -> None:
    """Validate spx_command_names.json (format, unique names, numbers in the game's tables)."""
    data = json.loads(NAMES.read_text(encoding="utf-8"))
    commands = json.loads(COMMANDS.read_text(encoding="utf-8"))
    problems, count = [], 0
    for table, entries in data.items():
        if table == "note":
            continue
        if table not in ("character", "system") or not isinstance(entries, dict):
            problems.append(f"{table}: not a command table")
            continue
        seen: dict = {}
        for n, e in entries.items():
            where = f"{table} {n}"
            if n not in commands[table]["commands"]:
                problems.append(f"{where}: no such command in the game's table")
            name = e.get("name", "")
            if not re.fullmatch(r"[a-z][a-z0-9_]{2,47}", name):
                problems.append(f"{where}: name {name!r} is not snake_case of 3-48 characters")
            if name in seen:
                problems.append(f"{where}: name {name!r} already used by command {seen[name]}")
            seen[name] = n
            if e.get("confidence") not in ("high", "medium", "low"):
                problems.append(f"{where}: confidence must be high, medium or low")
            if not e.get("evidence"):
                problems.append(f"{where}: evidence is missing")
            extra = set(e) - {"name", "args", "about", "confidence", "evidence"}
            if extra:
                problems.append(f"{where}: unknown fields {sorted(extra)}")
            count += 1
    for p in problems:
        print(p)
    print(f"{count} command names, {len(problems)} problem(s)")
    if problems:
        sys.exit(1)


def cmd_stats(args) -> None:
    files = list(spx_files([Path(p) for p in args.paths] or [ASSETS]))
    mn, code_b, data_b, cmds = collections.Counter(), 0, 0, collections.Counter()
    for f in files:
        s = parse(f.read_bytes())
        lay = layout(s)
        prev = None
        for at in sorted(lay.insns):
            i = lay.insns[at]
            mn[i.mnemonic] += 1
            code_b += i.size
            if i.mnemonic == "cmd" and prev is not None:
                n = code_target(prev, i, 0)
                if n is not None:
                    cmds[n] += 1
            prev = i
        data_b += sum(b - a for a, b in lay.data)
    print(f"{len(files)} scripts: {code_b:,} bytes of instructions, {data_b:,} bytes of data")
    print("instructions: " + ", ".join(f"{k} {v:,}" for k, v in mn.most_common()))
    print(f"{len(cmds)} distinct game commands; most used: " +
          ", ".join(f"{k} ({v:,})" for k, v in cmds.most_common(12)))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("disasm"); s.add_argument("file"); s.add_argument("out", nargs="?")
    s.add_argument("--table", default="auto", choices=["auto", "character", "system", "none"])
    s.set_defaults(fn=cmd_disasm)
    s = sub.add_parser("asm"); s.add_argument("file"); s.add_argument("out"); s.set_defaults(fn=cmd_asm)
    s = sub.add_parser("verify"); s.add_argument("paths", nargs="*"); s.set_defaults(fn=cmd_verify)
    s = sub.add_parser("stats"); s.add_argument("paths", nargs="*"); s.set_defaults(fn=cmd_stats)
    s = sub.add_parser("usage"); s.add_argument("paths", nargs="*"); s.add_argument("--numbers")
    s.add_argument("--table", choices=["character", "system"]); s.add_argument("--json", action="store_true")
    s.set_defaults(fn=cmd_usage)
    s = sub.add_parser("check-names"); s.set_defaults(fn=cmd_check_names)
    s = sub.add_parser("commands"); s.add_argument("--elf", default=str(ASSETS / "disc/SLUS_209.98"))
    s.set_defaults(fn=cmd_commands)
    args = ap.parse_args()
    try:
        args.fn(args)
    except SpxError as e:
        sys.exit(f"error: {e}")


if __name__ == "__main__":
    main()
