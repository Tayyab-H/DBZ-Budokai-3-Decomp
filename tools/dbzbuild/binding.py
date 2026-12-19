"""Bind compiled C data references to original image addresses, and resolve symbols.

A function compiled in isolation emits its own strings, tables and literals in
.data/.rodata/.sdata/... sections. The original image already contains those
bytes at fixed addresses. For an equal-size body we read each referenced
address from the original instruction at the same relocation site, verify the
compiled data bytes equal the original bytes there (jump-table entries are
compared after relocation), and rebind the relocation to an absolute symbol
`dbzd_<ADDR>`. The full link then proves every instruction.

Undefined symbols are resolved automatically: explicit plan symbols, then
config/data_symbols.txt, then ledger function names, then an 8-hex-digit
address suffix in the name, and finally an address derived from the original
instruction (recorded; conflicting derivations are an error).
"""
from __future__ import annotations

import re
import struct
from pathlib import Path

from .objparse import parse_object

ROOT = Path(__file__).resolve().parents[2]
DATA_SYMBOLS = ROOT / "config" / "data_symbols.txt"
DATA_SECTIONS = {".rodata", ".data", ".sdata", ".sdata2", ".lit4", ".lit8", ".bss", ".sbss"}
NOBITS = {".bss", ".sbss"}
HI16, LO16, GPREL16, J26, W32 = 5, 6, 7, 4, 2


def sext16(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


class BindingError(ValueError):
    pass


def _target_address(kind: str, tw: list[int], cw: list[int], i: int, j: int | None,
                    fn_addr: int, gp: int) -> tuple[int, int]:
    """Return (target address referenced, compiled implicit addend) for one reference."""
    if kind == "hilo":
        t = ((tw[i] & 0xFFFF) << 16) + sext16(tw[j])
        a = ((cw[i] & 0xFFFF) << 16) + sext16(cw[j])
        return t & 0xFFFFFFFF, a
    if kind == "gprel":
        return (gp + sext16(tw[i])) & 0xFFFFFFFF, sext16(cw[i])
    if kind == "j26":
        t = ((fn_addr + 4 * i) & 0xF0000000) | ((tw[i] & 0x03FFFFFF) << 2)
        return t, (cw[i] & 0x03FFFFFF) << 2
    raise AssertionError(kind)


def references(obj: bytes, fn_name: str, target_words: list[int], fn_addr: int, gp: int):
    """Yield (symbol_index, symbol, address_of_symbol, relocation offsets) per referenced symbol."""
    secs, syms, relocs = parse_object(obj)
    fsym = [s for s in syms if s["name"] == fn_name and (s["info"] & 0xF) == 2 and s["size"] > 0]
    if len(fsym) != 1:
        raise BindingError(f"function symbol {fn_name!r} not found")
    fsym = fsym[0]
    text = secs[fsym["shndx"]]
    start, size = fsym["value"], fsym["size"]
    cw = list(struct.unpack_from("<%dI" % (size // 4), obj, text["offset"] + start))
    rel = sorted((o - start, si, t) for o, si, t in relocs.get(text["index"], [])
                 if start <= o < start + size)
    by_symbol: dict[int, list[tuple[int, int]]] = {}
    for off, si, t in rel:
        by_symbol.setdefault(si, []).append((off, t))
    out = []
    for si, items in by_symbol.items():
        sym = syms[si]
        is_section = (sym["info"] & 0xF) == 3
        sec_name = secs[sym["shndx"]]["name"] if 0 < sym["shndx"] < len(secs) else None
        if sym["shndx"] == 0:
            kind = "undefined"
        elif sec_name in DATA_SECTIONS:
            kind = "data"
        elif sec_name and sec_name.startswith(".text"):
            kind = "text"  # calls/pointers to this object's code (static helpers, recursion)
        else:
            continue
        addr = None
        if len(target_words) == len(cw):
            for n, (off, t) in enumerate(items):
                i = off // 4
                if t == HI16:
                    lo = next((o for o, tt in items[n + 1:] if tt == LO16), None)
                    if lo is None:
                        continue
                    T, a = _target_address("hilo", target_words, cw, i, lo // 4, fn_addr, gp)
                elif t == GPREL16:
                    T, a = _target_address("gprel", target_words, cw, i, None, fn_addr, gp)
                elif t == J26:
                    T, a = _target_address("j26", target_words, cw, i, None, fn_addr, gp)
                else:
                    continue
                addr = (T - a) & 0xFFFFFFFF
                break
        out.append({"index": si, "name": sym["name"] or (sec_name or ""), "kind": kind,
                    "section": sec_name, "is_section": is_section, "value": sym["value"],
                    "size": sym["size"], "address": addr, "offsets": [o for o, _ in items],
                    "types": sorted({t for _, t in items})})
    return secs, syms, relocs, out


def bind_function(obj: bytes, fn_name: str, fn_addr: int, target_words: list[int], gp: int,
                  read_target, resolve, bind_undefined: bool = False) -> dict:
    """Compute relocation overrides and verify generated data for one compiled function.

    read_target(addr, size) -> bytes or None (None when not file-backed, e.g. BSS).
    resolve(name) -> address or None for undefined symbols referenced from data tables.
    bind_undefined: also rebind each undefined-symbol relocation to the address the
    original instruction uses (library objects, where SDK-internal names may not be
    globally consistent with the game's link).
    Returns {"overrides": {offset: symbol}, "defines": {symbol: addr},
             "derived": {undefined_name: addr}, "data": [evidence...]}.
    """
    secs, syms, relocs, refs = references(obj, fn_name, target_words, fn_addr, gp)
    result = {"overrides": {}, "defines": {}, "derived": {}, "data": []}
    local_derived: dict[tuple[int, int], int] = {}
    for ref in refs:
        if ref["kind"] == "undefined":
            if ref["address"] is not None:
                if bind_undefined:
                    name = f"dbzd_{ref['address']:08X}"
                    for off in ref["offsets"]:
                        result["overrides"][off] = name
                    result["defines"][name] = ref["address"]
                else:
                    result["derived"][ref["name"]] = ref["address"]
            elif bind_undefined:
                raise BindingError(f"{fn_name}: cannot derive address of {ref['name']}")
            continue
        if ref["address"] is None:
            raise BindingError(
                f"{fn_name}: cannot locate generated data {ref['name']} ({ref['section']}) in the "
                "original; the body is not equal-size or the reference shape differs")
        base = ref["address"]
        if ref["kind"] == "text":
            name = f"dbzd_{base:08X}"
            for off in ref["offsets"]:
                result["overrides"][off] = name
            result["defines"][name] = base
            continue
        # Section of this symbol, and the bytes it covers.
        sym = syms[ref["index"]]
        sec = secs[sym["shndx"]]
        lo = 0 if ref["is_section"] else sym["value"]
        n = sec["size"] - lo if (ref["is_section"] or not sym["size"]) else sym["size"]
        name = f"dbzd_{base:08X}"
        for off in ref["offsets"]:
            result["overrides"][off] = name
        result["defines"][name] = base
        evidence = {"symbol": ref["name"], "section": ref["section"], "address": f"0x{base:08X}",
                    "bytes": n}
        if ref["section"] not in NOBITS:
            compiled = bytearray(obj[sec["offset"] + lo: sec["offset"] + lo + n])
            # Apply data relocations (jump tables, pointer tables) as the linker would.
            for r_off, si, t in relocs.get(sec["index"], []):
                if not lo <= r_off < lo + n:
                    continue
                if t != W32:
                    raise BindingError(f"{fn_name}: unsupported relocation type {t} inside {ref['name']}")
                rs = syms[si]
                embedded = struct.unpack_from("<I", compiled, r_off - lo)[0]
                fsym = next(s for s in syms if s["name"] == fn_name and (s["info"] & 0xF) == 2)
                if rs["shndx"] == 0:
                    sym_addr = resolve(rs["name"])
                    if sym_addr is None:
                        # Derive the pointee from the original table word (checked for consistency).
                        word = read_target(base + r_off - lo, 4)
                        if word is None:
                            raise BindingError(f"{fn_name}: data table entry references unresolved {rs['name']}")
                        sym_addr = (struct.unpack("<I", word)[0] - embedded) & 0xFFFFFFFF
                        result["derived"][rs["name"]] = sym_addr
                elif rs["shndx"] == fsym["shndx"]:
                    # This function's own .text (jump-table labels).
                    sym_addr = fn_addr - fsym["value"] + (0 if (rs["info"] & 0xF) == 3 else rs["value"])
                elif secs[rs["shndx"]]["name"].startswith(".text"):
                    # Another code section of this object: derive from the original table word.
                    word = read_target(base + r_off - lo, 4)
                    sym_addr = (struct.unpack("<I", word)[0] - embedded) & 0xFFFFFFFF if word else 0
                elif secs[rs["shndx"]]["name"] in DATA_SECTIONS:
                    # Pointer into this function's own data: resolve through its binding.
                    other = next((x for x in refs if x["index"] == si), None)
                    if other is not None and other["address"] is not None:
                        sym_addr = other["address"]
                    else:
                        # Data this function never addresses directly (e.g. a buffer named only in
                        # a pointer table): derive it from the original table word, like an
                        # undefined symbol. Every pointer to the same symbol must agree.
                        word = read_target(base + r_off - lo, 4)
                        if word is None:
                            raise BindingError(f"{fn_name}: data pointer to unbound {rs['name']}")
                        sym_addr = (struct.unpack("<I", word)[0] - embedded) & 0xFFFFFFFF
                        key = (si, rs["value"])
                        if local_derived.setdefault(key, sym_addr) != sym_addr:
                            raise BindingError(f"{fn_name}: inconsistent addresses for {rs['name']}")
                else:
                    raise BindingError(f"{fn_name}: unsupported data relocation target {rs['name']}")
                struct.pack_into("<I", compiled, r_off - lo, (sym_addr + embedded) & 0xFFFFFFFF)
            original = read_target(base, n)
            if original is None:
                raise BindingError(f"{fn_name}: generated data {ref['name']} at 0x{base:08X} is not file-backed")
            if bytes(compiled) != original:
                bad = next(k for k in range(n) if compiled[k] != original[k])
                raise BindingError(f"{fn_name}: generated data {ref['name']} differs from the original "
                                   f"at 0x{base + bad:08X}")
            evidence["verified"] = True
        else:
            evidence["verified"] = "nobits"
        result["data"].append(evidence)
    return result


# ----------------------------------------------------------------- symbol resolution
ADDRESS_SUFFIX = re.compile(r"(?:^|_)(?:0x)?([0-9A-Fa-f]{8})$")


def ledger_function_addresses(ledger_rows) -> dict[str, int]:
    """Function names from config/functions.csv: every alias, first row wins."""
    names: dict[str, int] = {}
    for row in ledger_rows:
        addr = int(row["address"], 16)
        for n in (row.get("aliases") or "").split("|"):
            n = n.strip()
            if n and n not in names:
                names[n] = addr
        names.setdefault(f"FUN_{addr:08x}", addr)
    return names


def load_data_symbols() -> dict[str, int]:
    out: dict[str, int] = {}
    for path in (DATA_SYMBOLS,):
        if not path.exists():
            continue
        for line in path.read_text(encoding="utf-8").splitlines():
            line = line.split("#", 1)[0].strip()
            if line:
                name, addr = line.split()[:2]
                out[name] = int(addr, 16)
    return out


class SymbolResolver:
    def __init__(self, explicit: dict[str, str], ledger_rows):
        self.explicit = {k: int(v, 16) if isinstance(v, str) else int(v) for k, v in explicit.items()}
        self.data = load_data_symbols()
        self.functions = ledger_function_addresses(ledger_rows)
        self.derived: dict[str, set[int]] = {}

    def add_derived(self, name: str, addr: int) -> None:
        self.derived.setdefault(name, set()).add(addr)

    def lookup(self, name: str) -> tuple[int | None, str]:
        for source, table in (("plan", self.explicit), ("data_symbols", self.data),
                              ("ledger", self.functions)):
            if name in table:
                return table[name], source
        m = ADDRESS_SUFFIX.search(name)
        if m:
            return int(m.group(1), 16), "name_suffix"
        found = self.derived.get(name)
        if found and len(found) == 1:
            return next(iter(found)), "derived"
        if found:
            raise BindingError(f"symbol {name} derived inconsistently: "
                               + ", ".join(f"0x{a:08X}" for a in sorted(found)))
        return None, "unresolved"

    def resolve(self, name: str) -> int | None:
        return self.lookup(name)[0]
