#!/usr/bin/env python3
"""Build SLUS_209.98 from the C in src/ and your own copy of the game.

Every function listed in config/build.json is compiled from src/ with the original compiler
and placed at its original address. Everything else (functions not yet reconstructed as C,
library code, data) is copied from your executable, orig/SLUS_209.98 (see tools/setup.py).
The result is linked with the original linker, put through the retail strip step, and compared
with your executable: an unmodified tree rebuilds it byte for byte.

Run on Linux (or WSL on Windows) with Python 3.10+. See docs/BUILDING.md.

  python3 tools/build.py              build build/SLUS_209.98 and compare with the original
  python3 tools/build.py --jobs 8     compile with 8 processes (default: all CPUs)
  python3 tools/build.py --no-verify  build without requiring an exact match (for mods)
"""
from __future__ import annotations

import argparse
import csv
import hashlib
import json
import math
import os
import re
import shutil
import struct
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from dbzbuild.binding import BindingError, SymbolResolver, bind_function  # noqa: E402
from dbzbuild.elf32 import Elf32  # noqa: E402
from dbzbuild.finalize import finalize  # noqa: E402
from dbzbuild.fragment import source_fragment, top_level_functions  # noqa: E402
from dbzbuild.headers import header_dependencies  # noqa: E402
from dbzbuild.objextract import extract as extract_function_object  # noqa: E402
from dbzbuild.objextract import symbol_table as read_object_symbols  # noqa: E402
from dbzbuild.objparse import parse_object  # noqa: E402
from dbzbuild.static_helper import check_calls, compiled_targets  # noqa: E402

CONFIG = ROOT / "config" / "build.json"
FUNCTIONS = ROOT / "config" / "functions.csv"
ORIG = ROOT / "orig" / "SLUS_209.98"
BUILD = ROOT / "build"
GENERATED_DATA_SECTIONS = (".rodata", ".data", ".sdata", ".sdata2", ".lit4", ".lit8", ".bss", ".sbss")
ENV = {"HOME": "/tmp", "PATH": "/usr/bin:/bin", "LANG": "C", "LC_ALL": "C", "TZ": "UTC"}
PROFILES = {"O0", "O1", "O2", "O3", "O4", "O2p", "O2s", "O0,p", "O1,p", "O2,p", "O3,p", "O4,p",
            "O2,s", "O3,s"}


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def canonical(value) -> bytes:
    return json.dumps(value, sort_keys=True, separators=(",", ":")).encode()


def fail(message: str) -> None:
    raise SystemExit(f"error: {message}")


# ------------------------------------------------------------------ toolchain
class Toolchain:
    """The original Metrowerks tools, run through wibo. Paths come from toolchain.json if it
    exists, else from the default layout under toolchain/ (docs/BUILDING.md)."""

    def __init__(self, cfg: dict):
        local = ROOT / "toolchain.json"
        paths = json.loads(local.read_text(encoding="utf-8")) if local.exists() else {}
        base = Path(paths.get("root", ROOT / "toolchain"))
        tc = cfg["toolchain"]
        self.wibo = Path(paths.get("wibo", base / "wibo"))
        self.compilers = {cid: Path(paths.get("compilers", {}).get(cid, base / cid / "mwccps2.exe"))
                          for cid in tc["compilers"]}
        asm = tc["assembler"]
        self.assembler = Path(paths.get("assembler", base / asm["package"] / asm["file"]))
        self.linker = Path(paths.get("linker", base / tc["linker"]["id"] / tc["linker"]["file"]))
        # The Metrowerks tools decide the output, so they must be the exact versions. wibo only
        # loads them: another version is reported, not refused.
        expected = {self.assembler: asm["sha256"], self.linker: tc["linker"]["sha256"]}
        expected.update({self.compilers[cid]: digest for cid, digest in tc["compilers"].items()})
        for path, digest in expected.items():
            if not path.is_file():
                fail(f"missing tool {path} (see docs/BUILDING.md)")
            if sha256(path.read_bytes()) != digest:
                fail(f"{path} is not the expected version (SHA-256 {digest})")
        if not self.wibo.is_file():
            fail(f"missing {self.wibo} (see docs/BUILDING.md)")
        if sha256(self.wibo.read_bytes()) != tc["wibo_sha256"]:
            print(f"note: {self.wibo} is not the wibo build this was tested with; "
                  "if the build fails, try that one (docs/BUILDING.md)")
        if not os.access(self.wibo, os.X_OK):
            fail(f"{self.wibo} is not executable (chmod +x it)")

    def run(self, workdir: Path, tool: Path, args: list[str]) -> str:
        cmd = ["/usr/bin/env", "-i", *[f"{k}={v}" for k, v in ENV.items()],
               str(self.wibo), "-C", str(workdir), str(tool), *args]
        p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=600)
        out = p.stdout.decode("latin-1", "replace")
        if p.returncode:
            raise RuntimeError(f"{tool.name} failed ({p.returncode}) in {workdir}:\n{out[-3000:]}")
        return out


# ------------------------------------------------------------------ helpers
def has_delay_slot(word: int) -> bool:
    opcode = word >> 26
    if opcode == 0:
        return (word & 63) in (8, 9)
    if opcode == 1:
        return ((word >> 16) & 31) in (0, 1, 2, 3, 16, 17, 18, 19)
    if opcode in (2, 3, 4, 5, 6, 7, 20, 21, 22, 23):
        return True
    return opcode in (16, 17, 18) and ((word >> 21) & 31) == 8


def guard_relocation_pairs(data: bytes, sections: list[dict], label: str) -> None:
    """Reject a REL table whose trailing HI16 has no LO16 (the linker would scan past it)."""
    for section in sections:
        if section["type"] != 9:
            continue
        start, size = section["offset"], section["size"]
        if start < 0 or size < 0 or start + size > len(data) or size % 8:
            raise ValueError(f"{label}: invalid REL table {section['name']}")
        for index in range(start + size - 8, start - 1, -8):
            offset, info = struct.unpack_from("<II", data, index)
            if info & 0xFF == 6:
                break
            if info & 0xFF == 5:
                raise ValueError(f"{label}: unpaired HI16 at {offset:#x} in {section['name']}")


def incbin_lines(orig: Path, file_offset: int, length: int) -> list[str]:
    # The assembler crashes on a single .incbin of 1001-1024 bytes: split those.
    lengths = [1000, length - 1000] if 1000 < length <= 1024 else [length]
    out = []
    for n in lengths:
        if n > 0:
            out.append(f'.incbin "{orig}", {file_offset}, {n}')
            file_offset += n
    return out


class Store:
    """Content-addressed build outputs under build/cache/."""

    def __init__(self, root: Path):
        self.root = root

    def path(self, key: str, name: str = "result.o") -> Path:
        return self.root / key[:2] / key / name

    def get(self, key: str) -> bytes | None:
        p = self.path(key)
        return p.read_bytes() if p.exists() else None

    def put(self, key: str, data: bytes) -> Path:
        p = self.path(key)
        p.parent.mkdir(parents=True, exist_ok=True)
        tmp = p.with_suffix(".tmp")
        tmp.write_bytes(data)
        tmp.replace(p)
        return p


def compile_unit(tc: Toolchain, store: Store, fragment: str, headers: dict[str, Path],
                 compiler: str, flags: list[str]) -> tuple[str, bytes]:
    header_bytes = {name: path.read_bytes() for name, path in sorted(headers.items())}
    key = sha256(canonical({"format": "compile-v1", "compiler": tc.compilers[compiler].name,
                            "compiler_sha256": sha256(tc.compilers[compiler].read_bytes()),
                            "flags": flags, "source": sha256(fragment.encode()),
                            "headers": {n: sha256(b) for n, b in header_bytes.items()}}))
    cached = store.get(key)
    if cached is not None:
        return key, cached
    job = BUILD / "tmp" / key[:16]
    shutil.rmtree(job, ignore_errors=True)
    job.mkdir(parents=True)
    (job / "input.c").write_text(fragment, encoding="utf-8")
    for name, data in header_bytes.items():
        (job / name).write_bytes(data)
    tc.run(job, tc.compilers[compiler],
           ["-c", *flags, "-nostdinc", "-I-", "-i", str(job), "-cwd", "include",
            "-o", str(job / "out.o"), str(job / "input.c")])
    raw = (job / "out.o").read_bytes()
    store.put(key, raw)
    shutil.rmtree(job, ignore_errors=True)
    return key, raw


def assemble(tc: Toolchain, store: Store, text: str, orig_sha: str) -> bytes:
    key = sha256(canonical({"format": "assemble-v1", "source": sha256(text.encode()),
                            "orig": orig_sha, "assembler": sha256(tc.assembler.read_bytes())}))
    cached = store.get(key)
    if cached is not None:
        return cached
    job = BUILD / "tmp" / ("a" + key[:15])
    shutil.rmtree(job, ignore_errors=True)
    job.mkdir(parents=True)
    (job / "input.s").write_text(text, encoding="ascii")
    tc.run(job, tc.assembler, ["-gnu", "-endian", "little", "-o", str(job / "out.o"), str(job / "input.s")])
    raw = (job / "out.o").read_bytes()
    store.put(key, raw)
    shutil.rmtree(job, ignore_errors=True)
    return raw


# ------------------------------------------------------------------ build
def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--no-verify", action="store_true",
                    help="write the executable even if it differs from the original")
    args = ap.parse_args()
    started = time.monotonic()

    cfg = json.loads(CONFIG.read_text(encoding="utf-8"))
    if not ORIG.is_file():
        fail(f"{ORIG.relative_to(ROOT)} not found: run tools/setup.py with your disc image first")
    target_data = ORIG.read_bytes()
    orig_sha = sha256(target_data)
    if orig_sha != cfg["target"]["sha256"]:
        fail(f"{ORIG.relative_to(ROOT)} is not the USA retail executable (SHA-256 {orig_sha})")
    orig_path = ORIG.resolve()
    tc = Toolchain(cfg)
    store = Store(BUILD / "cache")

    target = Elf32.from_bytes(target_data, "SLUS_209.98")
    loads = [p for p in target.programs if p["type"] == 1 and p["filesz"] > 0]
    if len(loads) != 1:
        fail("expected one file-backed load segment")
    segment = loads[0]
    seg_start, seg_file = segment["vaddr"], segment["offset"]
    seg_end, seg_file_end = seg_start + segment["filesz"], seg_file + segment["filesz"]
    bss_size = segment["memsz"] - segment["filesz"]

    with FUNCTIONS.open(newline="", encoding="utf-8") as f:
        ledger_rows = list(csv.DictReader(f))
    sizes = {int(r["address"], 16): int(r["size"]) for r in ledger_rows}

    groups = {g["id"]: g for g in cfg.get("compile_groups", [])}
    group_of = {n: gid for gid, g in groups.items() for n in g["functions"]}
    placements = cfg.get("rodata_placements", [])
    placement_owners = {p["function"] for p in placements}
    default_compiler = cfg["toolchain"]["default_compiler"]
    default_profile = cfg["toolchain"]["default_profile"]

    # 1. Compile units.
    functions = []
    cache: dict = {}
    for entry in cfg["functions"]:
        address = int(entry["address"], 16)
        size = sizes[address]
        offset = target.vaddr_to_offset(address, size)
        if offset is None or not seg_start <= address < address + size <= seg_end or size % 4:
            fail(f"{entry['name']}: bad extent")
        last = struct.unpack_from("<I", target_data, offset + size - 4)[0]
        if has_delay_slot(last):
            fail(f"{entry['name']}: extent ends inside a branch delay slot")
        source = ROOT / entry["source"]
        gid = group_of.get(entry["name"])
        group = groups.get(gid)
        if group and group.get("whole_source"):
            fragment = source.read_text(encoding="utf-8-sig")
        elif group:
            fragment, _ = source_fragment(source, entry["name"], cache,
                                          included_functions=set(group["functions"]),
                                          retain_static_definitions=True,
                                          inline_static_definitions=bool(group.get("inline_static_definitions")))
        else:
            fragment, _ = source_fragment(source, entry["name"], cache)
        profile = entry.get("profile", default_profile)
        if profile not in PROFILES:
            fail(f"{entry['name']}: unsupported profile {profile}")
        functions.append({**entry, "address_int": address, "length": size, "file_offset": offset,
                          "fragment": fragment, "group": gid,
                          "compiler": entry.get("compiler", default_compiler),
                          "flags": [f"-{profile}", *entry.get("compiler_flags", [])]})
    functions.sort(key=lambda fn: fn["address_int"])
    for a, b in zip(functions, functions[1:]):
        if a["address_int"] + a["length"] > b["address_int"]:
            fail(f"{a['name']} overlaps {b['name']}")

    units: dict[tuple, dict] = {}
    for fn in functions:
        unit = ("group", fn["group"]) if fn["group"] else ("function", fn["name"])
        if unit not in units:
            headers = header_dependencies(fn["fragment"], ROOT / fn["source"])
            units[unit] = {"fragment": fn["fragment"], "headers": headers,
                           "compiler": fn["compiler"], "flags": fn["flags"]}
        fn["unit"] = unit
    print(f"compiling {len(units)} units with {args.jobs} jobs ...", flush=True)
    done = 0

    def work(item):
        nonlocal done
        unit_key, unit = item
        key, raw = compile_unit(tc, store, unit["fragment"], unit["headers"], unit["compiler"], unit["flags"])
        unit["key"], unit["raw"] = key, raw
        done += 1
        if done % 500 == 0:
            print(f"  {done}/{len(units)}", flush=True)

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for _ in pool.map(work, units.items()):
            pass

    # 2. Place each compiled function at its original address.
    resolver = SymbolResolver(cfg.get("absolute_symbols", {}), ledger_rows)
    gp = int(cfg["gp_address"], 16)
    generated_data_symbols: dict[str, int] = {}
    link_dir = BUILD / "link"
    shutil.rmtree(link_dir, ignore_errors=True)
    (link_dir / "o").mkdir(parents=True)

    def read_original(addr: int, size: int) -> bytes | None:
        off = target.vaddr_to_offset(addr, size)
        return None if off is None else target_data[off:off + size]

    for fn in functions:
        unit = units[fn["unit"]]
        raw = unit["raw"]
        if fn["group"]:
            elf = Elf32.from_bytes(raw, fn["group"])
            text = next((s for s in elf.sections if s["name"] == ".text" and s["type"] == 1), None)
            symtab = next((i for i, s in enumerate(elf.sections) if s["type"] == 2 and int(s["entsize"]) >= 16), None)
            if text is None or symtab is None:
                fail(f"compile group {fn['group']} produced no .text or symbols")
            symbols, _ = read_object_symbols(elf, symtab)
            targets: dict = {}
            for sym in symbols:
                if (int(sym["info"]) & 0xF) == 2 and int(sym["shndx"]) == int(text["index"]) and sym["name"]:
                    k = (".text", int(sym["value"]))
                    if k in targets and targets[k] != sym["name"]:
                        targets.pop(k)
                    else:
                        targets[k] = str(sym["name"])
            helper = groups[fn["group"]].get("static_helper")
            if helper:
                targets = compiled_targets(raw, fn["name"], helper["name"])
            group_obj = BUILD / "tmp" / f"group_{fn['group']}.o"
            group_obj.parent.mkdir(parents=True, exist_ok=True)
            group_obj.write_bytes(raw)
            raw, evidence = extract_function_object(group_obj, fn["name"], targets)
            if helper:
                code = target_data[fn["file_offset"]:fn["file_offset"] + fn["length"]]
                check_calls(evidence, code, fn["address_int"], helper["name"], int(helper["address"], 16))
        elif fn["name"] not in placement_owners:
            sections, _, _ = parse_object(raw)
            has_data = any(s["name"] in GENERATED_DATA_SECTIONS and s["size"] for s in sections)
            words = list(struct.unpack_from(f"<{fn['length'] // 4}I", target_data, fn["file_offset"]))
            try:
                binding = bind_function(raw, fn["name"], fn["address_int"], words, gp, read_original,
                                        resolver.resolve)
            except BindingError as exc:
                fail(str(exc))
            for name, address in binding["derived"].items():
                resolver.add_derived(name, address)
            bodies = sum(1 for s in sections if s["name"] == ".text" and s["type"] == 1 and s["size"])
            if has_data or binding["overrides"] or bodies > 1:
                generated_data_symbols.update(binding["defines"])
                scratch = BUILD / "tmp" / f"{fn['name']}.o"
                scratch.parent.mkdir(parents=True, exist_ok=True)
                scratch.write_bytes(raw)
                raw, _ = extract_function_object(scratch, fn["name"], {}, binding["overrides"])
                scratch.unlink()
        elf = Elf32.from_bytes(raw, fn["name"])
        guard_relocation_pairs(raw, elf.sections, fn["name"])
        texts = [s for s in elf.sections if s["name"] == ".text" and s["type"] == 1]
        if len(texts) != 1:
            fail(f"{fn['name']}: expected one .text section")
        text = texts[0]
        align = int(text["align"])
        if align and fn["address_int"] % align:
            # A fresh .text is 16-aligned; a function inside an original file may start on 8 or 4.
            lowered = math.gcd(align, fn["address_int"])
            if lowered < 4:
                fail(f"{fn['name']}: not instruction-aligned")
            field = elf.shoff + text["index"] * elf.shentsize + 32
            placed = bytearray(raw)
            struct.pack_into("<I", placed, field, lowered)
            raw = bytes(placed)
        fn["compiled_size"] = text["size"]
        if text["size"] > fn["length"]:
            fail(f"{fn['name']} compiled to {text['size']} bytes; it has {fn['length']} at its address. "
                 "A function cannot grow in place yet (docs/MODDING.md)")
        data_sizes = {sec: sum(s["size"] for s in elf.sections if s["name"] == sec and s["type"] == 1)
                      for sec in (".rodata", ".data")}
        expected = {sec: next((p["input_size"] for p in placements
                               if p["function"] == fn["name"] and p["section"] == sec), 0)
                    for sec in (".rodata", ".data")}
        if data_sizes != expected:
            fail(f"{fn['name']} generated unplaced data {data_sizes}")
        fn["object"] = f"o/f_{fn['address_int']:08X}.o"
        (link_dir / fn["object"]).write_bytes(raw)
        fn["object_bytes"] = raw

    # 3. Original bytes between, after and inside (short bodies) the compiled functions.
    print("assembling original-byte ranges ...", flush=True)
    pieces: list[tuple[str, str]] = []  # (object name, assembler text) in address order
    symbols_active = ["dbz_target_entry"]
    cursor = seg_file
    order: list[str] = []
    for index, fn in enumerate(functions):
        if fn["file_offset"] > cursor:
            start_addr = seg_start + cursor - seg_file
            sym = f"dbz_fallback_{start_addr:08X}"
            lines = [".text", f".globl {sym}", f"{sym}:"]
            length = fn["file_offset"] - cursor
            if index == 0 and start_addr <= target.entry < fn["address_int"]:
                entry_off = target.entry - start_addr
                lines += incbin_lines(orig_path, cursor, entry_off)
                lines += [".globl dbz_target_entry", "dbz_target_entry:"]
                lines += incbin_lines(orig_path, cursor + entry_off, length - entry_off)
            else:
                lines += incbin_lines(orig_path, cursor, length)
            name = f"o/g_{start_addr:08X}.o"
            pieces.append((name, "\n".join(lines) + "\n"))
            symbols_active.append(sym)
            order.append(name)
        order.append(fn["object"])
        symbols_active.append(fn["name"])
        tail = fn["length"] - fn["compiled_size"]
        if tail:
            sym = f"dbz_c_tail_{fn['address_int']:08X}"
            name = f"o/t_{fn['address_int']:08X}.o"
            text = "\n".join([".text", f".globl {sym}", f"{sym}:",
                              *incbin_lines(orig_path, fn["file_offset"] + fn["compiled_size"], tail)]) + "\n"
            pieces.append((name, text))
            symbols_active.append(sym)
            order.append(name)
        cursor = fn["file_offset"] + fn["length"]
    after_name = None
    if placements:
        p = placements[0]
        data_start, data_end = int(p["address"], 16), int(p["address"], 16) + int(p["size"])
        data_start_file, data_end_file = seg_file + data_start - seg_start, seg_file + data_end - seg_start
        if data_start_file > cursor:
            start_addr = seg_start + cursor - seg_file
            sym = f"dbz_fallback_{start_addr:08X}"
            name = f"o/g_{start_addr:08X}.o"
            pieces.append((name, "\n".join([".text", f".globl {sym}", f"{sym}:",
                                            *incbin_lines(orig_path, cursor, data_start_file - cursor)]) + "\n"))
            symbols_active.append(sym)
            order.append(name)
        if data_end_file < seg_file_end:
            sym = f"dbz_fallback_{data_end:08X}"
            after_name = f"o/g_{data_end:08X}.o"
            pieces.append((after_name, "\n".join([".section .text_after", f".globl {sym}", f"{sym}:",
                                                  *incbin_lines(orig_path, data_end_file,
                                                                seg_file_end - data_end_file)]) + "\n"))
            symbols_active.append(sym)
            order.append(after_name)
    elif cursor < seg_file_end:
        start_addr = seg_start + cursor - seg_file
        sym = f"dbz_fallback_{start_addr:08X}"
        name = f"o/g_{start_addr:08X}.o"
        pieces.append((name, "\n".join([".text", f".globl {sym}", f"{sym}:",
                                        *incbin_lines(orig_path, cursor, seg_file_end - cursor)]) + "\n"))
        symbols_active.append(sym)
        order.append(name)
    if bss_size:
        pieces.append(("o/bss.o", f".bss\n.globl dbz_fallback_bss\ndbz_fallback_bss:\n.space {bss_size}\n"))
        symbols_active.append("dbz_fallback_bss")
        order.append("o/bss.o")

    def assemble_piece(piece):
        name, text = piece
        raw = assemble(tc, store, text, orig_sha)
        guard_relocation_pairs(raw, Elf32.from_bytes(raw, name).sections, name)
        (link_dir / name).write_bytes(raw)

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        list(pool.map(assemble_piece, pieces))

    # 4. Link.
    undefined: set[str] = set()
    for fn in functions:
        _, syms, _ = parse_object(fn["object_bytes"])
        undefined.update(s["name"] for s in syms if s["shndx"] == 0 and s["name"])
    absolute = cfg.get("absolute_symbols", {})
    defined = set(symbols_active) | {"_gp"}
    resolved, unresolved = {}, []
    for name in sorted(undefined - defined - set(absolute)):
        if name in generated_data_symbols:
            continue
        address, _ = resolver.lookup(name)
        if address is None:
            unresolved.append(name)
        else:
            resolved[name] = f"0x{address:08X}"
    if unresolved:
        fail("unresolved symbols (add them to config/data_symbols.txt): " + ", ".join(unresolved[:40]))
    lcf = ["MEMORY", "{", f" main (RWX) : ORIGIN = 0x{seg_start:08X}, LENGTH = 0x{segment['memsz']:X}",
           "}", "FORCE_ACTIVE", "{"]
    lcf += [f"  {s}{',' if i + 1 < len(symbols_active) else ''}" for i, s in enumerate(symbols_active)]
    lcf += ["}", "SECTIONS", "{", ".main :", "{", f"  _gp = {cfg['gp_address']};"]
    lcf += [f"  {n} = {a};" for n, a in absolute.items()]
    lcf += [f"  {n} = {a};" for n, a in resolved.items()]
    lcf += [f"  {n} = 0x{a:08X};" for n, a in sorted(generated_data_symbols.items())]
    lcf.append("  GROUP(ROOT) (.text)")
    if placements:
        p = placements[0]
        start = int(p["address"], 16)
        lcf += [f"  . = 0x{start:08X};", f"  GROUP(ROOT) ({p['section']})",
                f"  . = 0x{start + int(p['size']):08X};", "  GROUP(ROOT) (.text_after)"]
    if bss_size:
        lcf += ["  . = ALIGN(0x80);", "  GROUP(ROOT) (.bss)"]
    lcf += ["} > main", "}", ""]
    (link_dir / "target.lcf").write_text("\n".join(lcf), encoding="ascii")
    # Link order is address order; the .text_after and .bss pieces come last.
    text_order = [o for o in order if o not in (after_name, "o/bss.o")]
    inputs = text_order + ([after_name] if after_name else []) + (["o/bss.o"] if bss_size else [])
    print(f"linking {len(inputs)} objects ...", flush=True)
    tc.run(link_dir, tc.linker, ["-nostdlib", "-main", "dbz_target_entry", "-o", "dbz.elf",
                                 *inputs, "target.lcf"])
    linked = (link_dir / "dbz.elf").read_bytes()

    # 5. Strip step and comparison.
    out, filled = finalize(linked, target_data)
    BUILD.mkdir(exist_ok=True)
    (BUILD / "SLUS_209.98").write_bytes(out)
    shutil.rmtree(BUILD / "tmp", ignore_errors=True)
    c_bytes = sum(fn["length"] for fn in functions)
    seconds = time.monotonic() - started
    if out == target_data:
        print(f"build/SLUS_209.98: identical to the original "
              f"({len(functions)} functions / {c_bytes:,} bytes built from C; {seconds:.0f} s)")
        return
    linked_elf = Elf32.from_bytes(linked, "dbz.elf")
    bad = []
    for fn in functions:
        off = linked_elf.vaddr_to_offset(fn["address_int"], fn["length"])
        body = linked[off:off + fn["length"]] if off is not None else b""
        if body != target_data[fn["file_offset"]:fn["file_offset"] + fn["length"]]:
            bad.append(fn["name"])
    diffs = sum(a != b for a, b in zip(out, target_data)) + abs(len(out) - len(target_data))
    print(f"build/SLUS_209.98: DIFFERS from the original ({diffs:,} bytes; "
          f"{len(bad)} functions differ{': ' + ', '.join(bad[:10]) if bad else ''})")
    if not args.no_verify:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
