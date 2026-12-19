"""Extract and rebuild AMB bundles, the Dimps engine's container format.

An AMB file packs related game files together: a stage's textures, models and effects, a
character's motion set, and so on. Bundles nest (an entry can itself be an AMB). Sonic 4 and
Sonic Generations 3DS, also by Dimps, use the same family. Budokai 3's version (3) is:

  0x00  "#AMB", 0x20, 0, 3 (version)
  0x10  entry count n, table offset (0x20), data offset (0x20 + 16n), name-table offset (0 = none)
  0x20  n entries of (offset, size, type, 0); an unused slot is (0, 0, 0, 0)
  data  each entry at the previous entry's end rounded up to 16 bytes, zero padding
  names optional, right after the data: n slots of 32 bytes (NUL-terminated, zero filled),
        original file names such as ".\\bind\\sp16grp.amt"

`type` tells the loader what an entry is: 1 = #AMO model, 2 = #AMT texture set, 3 = #AMM motion,
4 = #AMP, 5 = #AMC, 6 = #AML, 8 = #SPX script, 0xFFFFFFFF = anything else (other chunks, nested
bundles, sound banks). The rebuild reproduces every original bundle byte for byte.

Usage:
  python3 tools/assets/amb.py list    <file.amb>
  python3 tools/assets/amb.py extract <file.amb> [<out_dir>]   (default: <file>.d next to it)
  python3 tools/assets/amb.py pack    <dir> <out.amb>           (uses <dir>/amb.json)
  python3 tools/assets/amb.py verify  <files or directories ...> (rebuild in memory, compare)

`extract` unpacks nested bundles recursively into sub-directories and writes amb.json, which
records the entry order, types and names. Entries are named <index>_<original name> when the
bundle has names, else <index>.<ext> from the content.
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from dataclasses import dataclass
from pathlib import Path, PureWindowsPath

MAGIC = b"#AMB"
VERSION = 3
NO_TYPE = 0xFFFFFFFF
TYPE_NAMES = {1: "AMO", 2: "AMT", 3: "AMM", 4: "AMP", 5: "AMC", 6: "AML", 8: "SPX", NO_TYPE: None}


@dataclass
class Entry:
    data: bytes | None   # None = unused slot
    type: int
    name: str | None


def roundup(n: int, a: int = 16) -> int:
    return (n + a - 1) // a * a


def parse(d: bytes) -> list[Entry]:
    magic, w1, w2, ver, n, tab, data, names = struct.unpack_from("<4s7I", d, 0)
    if magic != MAGIC or (w1, w2, ver, tab) != (0x20, 0, VERSION, 0x20) or data != 0x20 + 16 * n:
        raise ValueError(f"unsupported AMB header {d[:32].hex()}")
    out = []
    for i in range(n):
        o, s, typ, z = struct.unpack_from("<4I", d, tab + 16 * i)
        name = None
        if names:
            name = d[names + 32 * i:names + 32 * i + 32].split(b"\0")[0].decode("latin-1")
        out.append(Entry(d[o:o + s] if s else None, typ, name))
    return out


def build(entries: list[Entry], with_names: bool) -> bytes:
    n = len(entries)
    out = bytearray(0x20 + 16 * n)
    for i, e in enumerate(entries):
        if e.data is None:
            continue  # unused slot: (0, 0, 0, 0)
        o = roundup(len(out))
        out += bytes(o - len(out)) + e.data
        struct.pack_into("<4I", out, 0x20 + 16 * i, o, len(e.data), e.type, 0)
    names = 0
    if with_names:
        names = roundup(len(out))
        out += bytes(names - len(out))
        for e in entries:
            raw = (e.name or "").encode("latin-1")
            if len(raw) > 31:
                raise ValueError(f"name too long for a 32-byte slot: {e.name}")
            out += raw + bytes(32 - len(raw))
    struct.pack_into("<4s7I", out, 0, MAGIC, 0x20, 0, VERSION, n, 0x20, 0x20 + 16 * n, names)
    return bytes(out)


def has_names(d: bytes) -> bool:
    return struct.unpack_from("<I", d, 0x1C)[0] != 0


def extension(data: bytes, next_data: bytes | None = None) -> str:
    if data[:1] == b"#" and data[1:4].isalnum():
        return data[1:4].decode("ascii").lower()
    if data[:8] == b"IECSsreV":                    # Sony SDK sound data (SCEIVers first)
        return "sq" if data[16:24] == b"IECSuqeS" else "hd"   # sequence, or bank header
    if next_data and next_data[:8] == b"IECSsreV" and next_data[16:24] == b"IECSdaeH":
        return "bd"                                 # a bank's sample body, stored just before it
    return "bin"


def file_name(i: int, entries: list[Entry], width: int) -> str:
    e = entries[i]
    if e.name:
        base = re.sub(r'[:*?"<>|]', "_", PureWindowsPath(e.name).name)
        return f"{i:0{width}}_{base}"
    nxt = entries[i + 1].data if i + 1 < len(entries) else None
    return f"{i:0{width}}.{extension(e.data, nxt)}"


def extract(d: bytes, out: Path) -> int:
    """Unpack bundle bytes d into directory out (nested bundles recursively); returns file count."""
    entries = parse(d)
    out.mkdir(parents=True, exist_ok=True)
    width = max(2, len(str(len(entries) - 1)))
    rows, count = [], 0
    for i, e in enumerate(entries):
        row = {"type": e.type if e.type != NO_TYPE else -1}
        if e.name is not None:
            row["name"] = e.name
        if e.data is None:
            row["file"] = None
        elif e.data[:4] == MAGIC:
            sub = file_name(i, entries, width)
            sub = (sub[:-4] if sub.lower().endswith(".amb") else sub) + ".d"
            count += extract(e.data, out / sub)
            row["bundle"] = sub
        else:
            row["file"] = file_name(i, entries, width)
            (out / row["file"]).write_bytes(e.data)
            count += 1
        rows.append(row)
    manifest = {"format": "AMB", "version": VERSION, "names": has_names(d), "entries": rows}
    (out / "amb.json").write_text(json.dumps(manifest, indent=0) + "\n", encoding="utf-8")
    return count


def pack(src: Path) -> bytes:
    """Rebuild a bundle from an extracted directory (nested bundles recursively)."""
    m = json.loads((src / "amb.json").read_text(encoding="utf-8"))
    entries = []
    for row in m["entries"]:
        typ = NO_TYPE if row["type"] == -1 else row["type"]
        if row.get("bundle"):
            data = pack(src / row["bundle"])
        elif row.get("file"):
            data = (src / row["file"]).read_bytes()
        else:
            data = None
        entries.append(Entry(data, typ, row.get("name")))
    return build(entries, m["names"])


def rebuild(d: bytes) -> bytes:
    """Parse and rebuild bundle bytes, nested bundles included (the round-trip check)."""
    entries = parse(d)
    for e in entries:
        if e.data is not None and e.data[:4] == MAGIC:
            e.data = rebuild(e.data)
    return build(entries, has_names(d))


def cmd_list(args) -> None:
    def show(d: bytes, indent: str) -> None:
        for i, e in enumerate(parse(d)):
            if e.data is None:
                print(f"{indent}{i:3}  (unused)")
                continue
            kind = TYPE_NAMES.get(e.type) or extension(e.data).upper()
            print(f"{indent}{i:3}  {len(e.data):9,}  {kind:5} {e.name or ''}")
            if e.data[:4] == MAGIC:
                show(e.data, indent + "     ")
    show(Path(args.file).read_bytes(), "")


def cmd_extract(args) -> None:
    src = Path(args.file)
    out = Path(args.out) if args.out else src.with_suffix(".d")
    print(f"{src.name}: {extract(src.read_bytes(), out)} files -> {out}")


def cmd_pack(args) -> None:
    data = pack(Path(args.dir))
    Path(args.out).write_bytes(data)
    print(f"{args.out}: {len(data):,} bytes")


def cmd_verify(args) -> None:
    files = []
    for s in args.paths:
        p = Path(s)
        files += sorted(p.rglob("*.amb")) if p.is_dir() else [p]
    bad = 0
    for f in files:
        d = f.read_bytes()
        try:
            ok = rebuild(d) == d
        except ValueError as e:
            ok = False
            print(f"{f}: {e}")
        if not ok:
            bad += 1
            print(f"{f}: DOES NOT rebuild identically")
    print(f"{len(files) - bad}/{len(files)} bundles rebuild byte-identically")
    if bad:
        sys.exit(1)


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("list"); s.add_argument("file"); s.set_defaults(fn=cmd_list)
    s = sub.add_parser("extract"); s.add_argument("file"); s.add_argument("out", nargs="?"); s.set_defaults(fn=cmd_extract)
    s = sub.add_parser("pack"); s.add_argument("dir"); s.add_argument("out"); s.set_defaults(fn=cmd_pack)
    s = sub.add_parser("verify"); s.add_argument("paths", nargs="+"); s.set_defaults(fn=cmd_verify)
    args = p.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
