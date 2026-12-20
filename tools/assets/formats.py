"""Inventory of the game's data formats, and the pointer structure of each file.

Most of the game's data files are loaded into memory whole and then "relocated": the loader for
the format turns the file's stored offsets into memory pointers, in place, and overwrites the
leading '#' of the tag with '!' so it is never done twice. The game keeps a table of those loaders
by tag (0x003F00C0, filled by register_format_dispatch_handler and dispatch_registered_resource_
format). Every loader here mirrors the game's own, so a file's pointer fields are exactly the
words the game rewrites, and nothing is guessed.

  tag  loader      what the decompiled code says
  AMB  0x001A5160  bundle: entry table, data area, optional name table
  AMO  0x0012CBA0  model: objects -> rows -> 5 channels (kind 4 = linked list); children are
                   whole nested files (#AMG geometry), relocated by their own loader
  AMG  0x0012C540  geometry: objects -> attachment -> subgroups -> surfaces / index lists
  AMT  0x0012C900  textures: no pointers (the loader is empty)
  AMM  0x0012C910  motion: objects; type 9 rows are pairs, type 25 rows are triples
  AMC  0x0012CE00  descriptors; kind 0x0D has 3 pointers, kind 0x1D 4
  AML  0x0012CF50  descriptors; kinds 0x09, 0x0A, 0x29, 0x4B
  AMP  0x0012D1B0  descriptors, each with a row of pointers
  AMA  0x0022E0B0  animation set: node trees (0x00227240), track records, two pointer tables
  AMK  0x001A5700  entry table
  AME  0x0020A0F0  effect: a binary tree of nodes (0x00209FC0)
  AMV  0x00219E00  entry table and one optional block (no files on the disc use it)
  MTA  0x002D04B0  table of 8-entry rows
  BCM  0x001AC400  variable-length records of pointers
  BSK  0x001AC330  skeleton: entry table, each entry with (value, pointer) pairs
  BPL  0x002A8980  no pointers (the loader is empty)
  LST  0x002A8970  no pointers (the loader is empty)

Formats without a loader here (#SPX scripts, #ATR/#AST/#ASE/#AWV effect tracks, #BFC, #MDD,
#MAS, #MAD, #CPU, #APL, #SKA, sound banks) are read by other code and are listed by the
inventory with their header fields only.

A loader that converts a word without testing it for zero is marked "always": such a field is a
pointer even when it holds 0 (it then points at the start of the file).

Usage:
  python3 tools/assets/formats.py inventory [dirs ...]   formats, counts, sizes; walks every file
                                                         (default assets/); fails if any pointer
                                                         leaves its file
  python3 tools/assets/formats.py tree <file>            every pointer of one file, and the
                                                         regions they divide it into
  --json PATH (inventory) also writes the per-format summary as JSON.
"""
from __future__ import annotations

import argparse
import collections
import json
import os
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ASSETS = ROOT / "assets"


class WalkError(Exception):
    pass


@dataclass
class Pointer:
    at: int          # file offset of the pointer word
    to: int          # file offset it points at, once relocated
    label: str       # path of the field, e.g. "objects[2].rows[0].channels"
    always: bool     # converted without a zero test


@dataclass
class Walk:
    """The pointer structure of one file, built by mirroring the game's loader."""
    data: bytes
    pointers: list[Pointer] = field(default_factory=list)
    nested: list[tuple[int, str]] = field(default_factory=list)   # (offset, tag) of nested files

    def u32(self, off: int) -> int:
        if off < 0 or off + 4 > len(self.data):
            raise WalkError(f"read of 4 bytes at 0x{off:X} is outside the file (0x{len(self.data):X} bytes)")
        return struct.unpack_from("<I", self.data, off)[0]

    def s32(self, off: int) -> int:
        v = self.u32(off)
        return v - (1 << 32) if v & 0x80000000 else v

    def s16(self, off: int) -> int:
        if off < 0 or off + 2 > len(self.data):
            raise WalkError(f"read of 2 bytes at 0x{off:X} is outside the file")
        return struct.unpack_from("<h", self.data, off)[0]

    def ptr(self, base: int, at: int, label: str, always: bool = False) -> int | None:
        """The pointer word at file offset `at`, relative to `base`: its target, or None if the
        loader skips it (zero and not `always`)."""
        v = self.u32(at)
        if v == 0 and not always:
            return None
        to = base + v
        if to > len(self.data):
            raise WalkError(f"{label} at 0x{at:X} points to 0x{to:X}, past the end of the file (0x{len(self.data):X})")
        self.pointers.append(Pointer(at, to, label, always))
        return to



def walk_amb(w: Walk, b: int) -> None:
    """0x001A5160 relocate_resource_header_contents."""
    count = w.s32(b + 0x10)
    entries = w.ptr(b, b + 0x14, "entries", always=True)
    w.ptr(b, b + 0x18, "data", always=True)
    w.ptr(b, b + 0x1C, "names")
    for i in range(max(count, 0)):
        w.ptr(b, entries + 16 * i, f"entries[{i}].data")


def walk_amo(w: Walk, b: int) -> None:
    """0x0012CBA0: children are nested files, relocated by the loader of their own tag."""
    object_count, child_count, row_count = w.s32(b + 0x10), w.s32(b + 0x18), w.s32(b + 0x20)
    children = w.ptr(b, b + 0x1C, "children")
    if children is not None:
        for i in range(max(child_count, 0)):
            child = w.ptr(b, children + 4 * i, f"children[{i}]", always=True)
            dispatch(w, child)
    objects = w.ptr(b, b + 0x14, "objects")
    if objects is not None:
        for i in range(max(object_count, 0)):
            o = objects + 0x20 * i
            rows = w.ptr(b, o + 0x4, f"objects[{i}].rows")
            if rows is not None:
                for j in range(max(row_count, 0)):
                    r = rows + 0x10 * j
                    w.ptr(b, r + 0x8, f"objects[{i}].rows[{j}].data")
                    channels = w.ptr(b, r + 0xC, f"objects[{i}].rows[{j}].channels")
                    if channels is None:
                        continue
                    for k in range(5):
                        c = channels + 0x10 * k
                        data = w.ptr(b, c + 0x8, f"objects[{i}].rows[{j}].channels[{k}].data")
                        if data is None or w.s32(c) != 4:
                            continue
                        link, n, seen = data, 0, set()
                        while link is not None:
                            if link in seen:
                                raise WalkError(f"objects[{i}].rows[{j}].channels[{k}]: link list loops at 0x{link:X}")
                            seen.add(link)
                            lab = f"objects[{i}].rows[{j}].channels[{k}].links[{n}]"
                            w.ptr(b, link + 4, lab + ".first")
                            w.ptr(b, link + 8, lab + ".second")
                            link, n = w.ptr(b, link, lab + ".next"), n + 1
            for name, off in (("a", 0x8), ("b", 0xC), ("c", 0x10)):
                w.ptr(b, o + off, f"objects[{i}].optional_{name}")
    w.ptr(b, b + 0x24, "optional_data")


def walk_amg(w: Walk, b: int) -> None:
    """0x0012C540: objects of 0x50 bytes; subgroups of 0x20 start 0x10 into the group table."""
    count = w.s32(b + 0x10)
    if count <= 0 or w.u32(b + 0x14) == 0:
        return
    objects = w.ptr(b, b + 0x14, "objects")
    w.ptr(b, b + 0x1C, "optional_data")
    for i in range(count):
        o = objects + 0x50 * i
        att = w.ptr(b, o + 0x34, f"objects[{i}].attachment")
        if att is not None:
            w.ptr(b, att + 0x4, f"objects[{i}].attachment.primary")
            table = w.ptr(b, att + 0x8, f"objects[{i}].attachment.groups")
            if table is not None:
                for g in range(max(w.s32(table + 0xC), 0)):
                    s = table + 0x10 + 0x20 * g
                    lab = f"objects[{i}].groups[{g}]"
                    surfaces = w.ptr(b, s + 0x8, lab + ".surfaces")
                    if surfaces is not None:
                        for j in range(max(w.s32(s + 0x4), 0)):
                            w.ptr(b, surfaces + 0x20 * j + 0xC, f"{lab}.surfaces[{j}].data", always=True)
                    indices = w.ptr(b, s + 0x10, lab + ".indices")
                    if indices is not None:
                        for j in range(max(w.s32(s + 0xC), 0)):
                            w.ptr(b, indices + 0x10 * j + 0xC, f"{lab}.indices[{j}].data", always=True)
            w.ptr(b, att + 0xC, f"objects[{i}].attachment.secondary")
        for off in (0x38, 0x3C, 0x40):
            w.ptr(b, o + off, f"objects[{i}].data_{off:02x}")


def walk_none(w: Walk, b: int) -> None:
    """AMT 0x0012C900, BPL 0x002A8980, LST 0x002A8970: the loader is empty."""


def walk_amm(w: Walk, b: int) -> None:
    """0x0012C910: objects of 0x10 bytes (type at +0, data at +0xC)."""
    count, values = w.s32(b + 0x10), w.s32(b + 0x18)
    if count <= 0 or w.u32(b + 0x14) == 0:
        return
    objects = w.ptr(b, b + 0x14, "objects")
    w.ptr(b, b + 0x1C, "optional_data")
    for i in range(count):
        o = objects + 0x10 * i
        data = w.ptr(b, o + 0xC, f"objects[{i}].data")
        if data is None:
            continue
        kind = w.s32(o)
        width = {9: 2, 25: 3}.get(kind)
        if width:
            for j in range(max(values, 0)):
                for k in range(width):
                    w.ptr(b, data + 4 * (width * j + k), f"objects[{i}].rows[{j}][{k}]")


def descriptor_table(w: Walk, b: int, stride: int, payload_at: int):
    count = w.s32(b + 0x10)
    if count <= 0 or w.u32(b + 0x14) == 0:
        return
    table = w.ptr(b, b + 0x14, "descriptors")
    w.ptr(b, b + 0x1C, "optional_data")
    for i in range(count):
        d = table + stride * i
        payload = w.ptr(b, d + payload_at, f"descriptors[{i}].payload")
        if payload is not None:
            yield i, d, payload


def walk_amc(w: Walk, b: int) -> None:
    """0x0012CE00: kind 0x1D relocates a fourth field at +0xC, then the three of kind 0x0D."""
    for i, d, p in descriptor_table(w, b, 0x10, 0xC):
        kind = w.u32(d)
        if kind == 0x1D:
            w.ptr(b, p + 0xC, f"descriptors[{i}].payload[3]")
        if kind in (0x0D, 0x1D):
            for k in range(3):
                w.ptr(b, p + 4 * k, f"descriptors[{i}].payload[{k}]")


def walk_aml(w: Walk, b: int) -> None:
    """0x0012CF50. Kinds 0x09 and 0x29 test field 2 before converting field 1 (the game's own
    test, kept as is)."""
    for i, d, p in descriptor_table(w, b, 0x10, 0xC):
        kind = w.u32(d)
        lab = f"descriptors[{i}].payload"
        if kind == 0x0A:
            w.ptr(b, p, lab + "[0]")
            w.ptr(b, p + 4, lab + "[1]")
        elif kind in (0x09, 0x29):
            w.ptr(b, p, lab + "[0]")
            if w.u32(p + 8):
                w.ptr(b, p + 4, lab + "[1]", always=True)
            if kind == 0x29:
                w.ptr(b, p + 8, lab + "[2]")
        elif kind == 0x4B:
            for k in range(4):
                w.ptr(b, p + 4 * k, f"{lab}[{k}]")


def walk_amp(w: Walk, b: int) -> None:
    """0x0012D1B0: each descriptor has a row of `fields_per_row` pointers."""
    per_row = w.s32(b + 0x18)
    for i, d, row in descriptor_table(w, b, 0x10, 0xC):
        for j in range(max(per_row, 0)):
            w.ptr(b, row + 4 * j, f"descriptors[{i}].row[{j}]")


def walk_node_tree(w: Walk, b: int, node: int, label: str, seen: set[int]) -> None:
    """0x00227240 relocate_resource_pointer_tree: two data pointers, two child nodes."""
    if node in seen:
        raise WalkError(f"{label}: node tree loops at 0x{node:X}")
    seen.add(node)
    w.ptr(b, node + 0xC, label + ".data_0c")
    w.ptr(b, node + 0x10, label + ".data_10")
    for off in (0x8, 0x4):
        child = w.ptr(b, node + off, f"{label}.child_{off:x}")
        if child is not None:
            walk_node_tree(w, b, child, f"{label}.child_{off:x}", seen)


def walk_ama(w: Walk, b: int) -> None:
    """0x0022E0B0 relocate_resource_graph (not yet decompiled; read from the assembly).

    Header: +0x10 tree count, +0x14 tree table; +0x18 track count n, +0x1C track table,
    +0x20 and +0x24 two more tables of n pointers. Each track has up to five parts (+0x4, +0x8,
    +0xC, +0x10, +0x18). The game converts a part shared by several tracks only once; so does
    this walk. In a part's (pointer, pointer) field pairs the second word gates both."""
    n = w.s32(b + 0x18)
    done: set[int] = set()

    def pair(part: int, lo: int, hi: int, lab: str) -> None:
        if w.u32(part + hi):
            w.ptr(b, part + hi, f"{lab}.data_{hi:02x}", always=True)
            w.ptr(b, part + lo, f"{lab}.data_{lo:02x}", always=True)

    tracks = w.ptr(b, b + 0x1C, "tracks")
    if tracks is not None:
        for i in range(max(n, 0)):
            t = w.ptr(b, tracks + 4 * i, f"tracks[{i}]")
            if t is None:
                continue
            for off, pairs in ((0x4, ((0x10, 0x14), (0x18, 0x1C))), (0x8, ((0x10, 0x14), (0x18, 0x1C))),
                               (0xC, ((0x18, 0x1C), (0x28, 0x2C), (0x20, 0x24))), (0x10, None)):
                lab = f"tracks[{i}].part_{off:02x}"
                part = w.ptr(b, t + off, lab)
                if part is None or part in done:
                    continue
                done.add(part)
                if pairs is None:
                    w.ptr(b, part + 0xC, lab + ".data_0c", always=True)
                    w.ptr(b, part + 0x8, lab + ".data_08", always=True)
                else:
                    for lo, hi in pairs:
                        pair(part, lo, hi, lab)
            w.ptr(b, t + 0x18, f"tracks[{i}].data_18")
    for off in (0x20, 0x24):
        table = w.ptr(b, b + off, f"table_{off:02x}")
        if table is not None:
            for i in range(max(n, 0)):
                w.ptr(b, table + 4 * i, f"table_{off:02x}[{i}]")
    trees = w.ptr(b, b + 0x14, "trees")
    if trees is not None:
        seen: set[int] = set()
        for i in range(max(w.s32(b + 0x10), 0)):
            node = w.ptr(b, trees + 4 * i, f"trees[{i}]")
            if node is not None:
                walk_node_tree(w, b, node, f"trees[{i}]", seen)


def walk_amk(w: Walk, b: int) -> None:
    """0x001A5700: +0x14 count, +0x18 entries of 0x10 bytes (pointer at +0xC)."""
    count = w.s32(b + 0x14)
    if count <= 0 or w.u32(b + 0x18) == 0:
        return
    entries = w.ptr(b, b + 0x18, "entries")
    for i in range(count):
        w.ptr(b, entries + 0x10 * i + 0xC, f"entries[{i}].data", always=True)


def walk_ame(w: Walk, b: int) -> None:
    """0x0020A0F0 -> 0x00209FC0: the root node at +0xC; every node has two children (+0x24,
    +0x28) and a data pointer (+0x2C)."""
    root = w.ptr(b, b + 0xC, "root", always=True)
    seen: set[int] = set()

    def node(n: int, lab: str) -> None:
        if n in seen:
            raise WalkError(f"{lab}: effect tree loops at 0x{n:X}")
        seen.add(n)
        for off in (0x24, 0x28):
            child = w.ptr(b, n + off, f"{lab}.child_{off:x}")
            if child is not None:
                node(child, f"{lab}.child_{off:x}")
        w.ptr(b, n + 0x2C, lab + ".data")

    node(root, "root")


def walk_amv(w: Walk, b: int) -> None:
    """0x00219E00: +0x18 optional block; +0x14 entries (count +0x10, pointer at +0xC)."""
    w.ptr(b, b + 0x18, "block")
    entries = w.ptr(b, b + 0x14, "entries")
    if entries is not None:
        for i in range(max(w.s32(b + 0x10), 0)):
            w.ptr(b, entries + 0x10 * i + 0xC, f"entries[{i}].data", always=True)


def walk_mta(w: Walk, b: int) -> None:
    """0x002D04B0: +0x4 row count, +0x8 rows of 8 entries x 0x10; entries 0-5 have a pointer
    at +0x8."""
    rows = w.ptr(b, b + 0x8, "rows", always=True)
    for i in range(max(w.s32(b + 0x4), 0)):
        for j in range(6):
            w.ptr(b, rows + 0x80 * i + 0x10 * j + 0x8, f"rows[{i}][{j}].data")


def walk_bcm(w: Walk, b: int) -> None:
    """0x001AC400: +0x4 record count, +0x8 records; a record holds a count at +0xE and that
    many pointers from +0x40 (records are 0x40 + 4 * count bytes)."""
    r = w.ptr(b, b + 0x8, "records", always=True)
    for i in range(max(w.s32(b + 0x4), 0)):
        n = w.s16(r + 0xE)
        for j in range(max(n, 0)):
            w.ptr(b, r + 0x40 + 4 * j, f"records[{i}].entries[{j}]", always=True)
        r += 0x40 + 4 * n


def walk_bsk(w: Walk, b: int) -> None:
    """0x001AC330 (not yet decompiled; read from the assembly): +0x10 count, +0x14 table of
    entries; an entry has +0x28 pair count and +0x2C pairs of 8 bytes (pointer at +4);
    +0x1C optional block."""
    table = w.ptr(b, b + 0x14, "entries", always=True)
    for i in range(max(w.s32(b + 0x10), 0)):
        e = w.ptr(b, table + 4 * i, f"entries[{i}]")
        if e is None:
            continue
        pairs = w.ptr(b, e + 0x2C, f"entries[{i}].pairs")
        if pairs is None:
            continue
        for j in range(max(w.s32(e + 0x28), 0)):
            w.ptr(b, pairs + 8 * j + 4, f"entries[{i}].pairs[{j}].data")
    w.ptr(b, b + 0x1C, "block")


LOADERS = {
    "AMB": (0x001A5160, walk_amb), "AMO": (0x0012CBA0, walk_amo), "AMG": (0x0012C540, walk_amg),
    "AMT": (0x0012C900, walk_none), "AMM": (0x0012C910, walk_amm), "AMC": (0x0012CE00, walk_amc),
    "AML": (0x0012CF50, walk_aml), "AMP": (0x0012D1B0, walk_amp), "AMA": (0x0022E0B0, walk_ama),
    "AMK": (0x001A5700, walk_amk), "AME": (0x0020A0F0, walk_ame), "AMV": (0x00219E00, walk_amv),
    "MTA": (0x002D04B0, walk_mta), "BCM": (0x001AC400, walk_bcm), "BSK": (0x001AC330, walk_bsk),
    "BPL": (0x002A8980, walk_none), "LST": (0x002A8970, walk_none),
}


def tag_at(data: bytes, off: int = 0) -> str | None:
    t = data[off:off + 4]
    if len(t) == 4 and t[:1] == b"#" and all(48 <= c < 58 or 65 <= c < 91 for c in t[1:]):
        return t[1:].decode("ascii")
    return None


def dispatch(w: Walk, off: int) -> None:
    """Relocate a nested file by its own tag, as dispatch_registered_resource_format does."""
    tag = tag_at(w.data, off)
    if tag is None:
        raise WalkError(f"nested file at 0x{off:X} has no tag")
    w.nested.append((off, tag))
    if tag not in LOADERS:
        raise WalkError(f"nested #{tag} at 0x{off:X} has no loader")
    LOADERS[tag][1](w, off)


def walk(data: bytes) -> Walk:
    w = Walk(data)
    tag = tag_at(data)
    if tag in LOADERS:
        LOADERS[tag][1](w, 0)
    return w


def kind_of(path: Path, head: bytes) -> str:
    tag = tag_at(head)
    if tag:
        return tag
    if head[:2] == b"\x80\x00":
        return "ADX"
    if head[:8] == b"IECSsreV":
        return "HD"
    return path.suffix.lstrip(".").upper() or "?"


def asset_files(dirs: list[Path]):
    """Every extracted file; a bundle whose .d directory exists is skipped (its entries are
    walked instead)."""
    for d in dirs:
        for dp, dn, fn in os.walk(d):
            dn.sort()
            for f in sorted(fn):
                if f.endswith(".json"):
                    continue
                p = Path(dp) / f
                if p.suffix.lower() == ".amb" and p.with_suffix(".d").is_dir():
                    continue
                yield p


def default_dirs() -> list[Path]:
    return sorted(p for p in ASSETS.iterdir() if p.is_dir() and (p / "afs.json").exists())


def cmd_inventory(args) -> None:
    dirs = [Path(d) for d in args.dirs] or default_dirs()
    if not dirs:
        raise SystemExit(f"no extracted archives under {ASSETS}; run tools/assets/extract.py first")
    rows: dict[str, dict] = collections.defaultdict(lambda: {
        "files": 0, "bytes": 0, "pointers": 0, "walked": 0, "stubs": 0, "nested": collections.Counter(),
        "headers": collections.Counter(), "errors": []})
    bundles = sum(1 for d in dirs for _ in d.rglob("amb.json"))
    for p in asset_files(dirs):
        data = p.read_bytes()
        k = kind_of(p, data[:16])
        r = rows[k]
        r["files"] += 1
        r["bytes"] += len(data)
        if tag_at(data) and len(data) >= 16:
            r["headers"][struct.unpack_from("<3I", data, 4)] += 1
        if k in LOADERS and len(data) < 0x10:
            r["stubs"] += 1   # a tag and a byte or two: a placeholder no loader is ever given
        elif k in LOADERS:
            try:
                w = walk(data)
            except WalkError as e:
                r["errors"].append(f"{p}: {e}")
                continue
            r["walked"] += 1
            r["pointers"] += len(w.pointers)
            r["nested"].update(t for _, t in w.nested)
    bad = 0
    print(f"{'format':7} {'files':>6} {'MB':>8}  {'loader':10} {'walked':>7} {'pointers':>9}  header words 4-15 (most common)")
    for k, r in sorted(rows.items(), key=lambda kv: -kv[1]["bytes"]):
        loader = f"0x{LOADERS[k][0]:08X}" if k in LOADERS else "-"
        walked = f"{r['walked'] + r['stubs']}/{r['files']}" if k in LOADERS else ""
        common = r["headers"].most_common(1)
        head = " ".join(f"{x:x}" for x in common[0][0]) + f" ({common[0][1]})" if common else ""
        print(f"{k:7} {r['files']:6} {r['bytes'] / 1e6:8.1f}  {loader:10} {walked:>7} "
              f"{r['pointers'] if k in LOADERS else '':>9}  {head}")
        if r["stubs"]:
            print(f"{'':7} {r['stubs']} placeholder file(s) of under 16 bytes, not walked")
        if r["nested"]:
            print(f"{'':7} nested: " + ", ".join(f"#{t} x{n}" for t, n in r["nested"].most_common()))
        for e in r["errors"][:5]:
            print(f"        ERROR {e}")
        bad += len(r["errors"])
    print(f"{bundles} bundles (AMB) unpacked into the directories above.")
    if args.json:
        out = {k: {"files": r["files"], "bytes": r["bytes"],
                   "loader": f"0x{LOADERS[k][0]:08X}" if k in LOADERS else None,
                   "walked": r["walked"], "stubs": r["stubs"], "pointers": r["pointers"], "nested": dict(r["nested"]),
                   "headers": [{"words": [f"0x{x:X}" for x in h], "files": n} for h, n in r["headers"].most_common(8)],
                   "errors": r["errors"]} for k, r in rows.items()}
        Path(args.json).write_text(json.dumps(out, indent=1) + "\n", encoding="utf-8")
    if bad:
        print(f"{bad} file(s) could not be walked")
        sys.exit(1)
    print("every file with a loader walks cleanly: all pointers stay inside their file")


def cmd_tree(args) -> None:
    p = Path(args.file)
    data = p.read_bytes()
    tag = tag_at(data)
    if tag not in LOADERS:
        raise SystemExit(f"{p.name}: #{tag} has no loader in the game's table" if tag else f"{p.name}: no #TAG header")
    w = walk(data)
    print(f"{p.name}: #{tag}, {len(data):,} bytes, loader 0x{LOADERS[tag][0]:08X}, {len(w.pointers)} pointers")
    for off, t in w.nested:
        print(f"  nested #{t} at 0x{off:X}")
    for q in sorted(w.pointers, key=lambda q: q.at)[:args.limit]:
        print(f"  0x{q.at:06X} -> 0x{q.to:06X}  {q.label}{'  (always)' if q.always else ''}")
    if len(w.pointers) > args.limit:
        print(f"  ... {len(w.pointers) - args.limit} more (--limit)")
    # Regions: the file divided at every pointer target, each named after the first field that
    # points at it.
    first: dict[int, str] = {}
    for q in w.pointers:
        first.setdefault(q.to, q.label)
    starts = sorted(set(first) | {0})
    print("regions:")
    for i, s in enumerate(starts[:args.limit]):
        end = starts[i + 1] if i + 1 < len(starts) else len(data)
        print(f"  0x{s:06X}-0x{end:06X} {end - s:8,} B  {first.get(s, 'header')}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("inventory")
    s.add_argument("dirs", nargs="*")
    s.add_argument("--json")
    s.set_defaults(fn=cmd_inventory)
    s = sub.add_parser("tree")
    s.add_argument("file")
    s.add_argument("--limit", type=int, default=200)
    s.set_defaults(fn=cmd_tree)
    args = ap.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
