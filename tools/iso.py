"""Extract and rebuild the game's DVD image (ISO9660 + UDF 1.02 bridge, as PS2 discs use).

`extract` copies every file off the user's disc image and records the disc layout: each file's
sector and size, where its ISO9660 directory record and UDF file entry live, and every
non-file sector that is not zero (the PS2 system area with the boot logo, volume descriptors,
path tables, directories, UDF descriptors and anchors).

`build` assembles an image from that layout and the files, any of which may be replaced (the
executable built from source, rebuilt archives, modded files). A file that keeps its sector
count stays where it was. If any file in a contiguous run of files changes size, that run is
re-laid out: the last run (the data files at the outer edge of the disc) is packed so it still
ends where it did, every other run is packed from where it started; the image size never
changes. Moved or resized files get their ISO9660 record (sector, size) and UDF file entry
(length, block count, extent, descriptor CRC and checksum) rewritten. The game opens files by
name (cdrom0:\\... paths and CACHE.LST), never by sector, so relocation is safe. An image built
from unchanged files is byte-identical to the original.

`check` re-reads an image independently of the layout file: it walks both file systems, checks
every UDF descriptor's tag checksum and CRC, that ISO9660 and UDF agree on every file's
sector and size, and that no two files overlap.

Usage:
  python3 tools/iso.py extract <image.iso> [<out_dir>]      (default assets/disc)
  python3 tools/iso.py build   <disc_dir> <out.iso> [PATH=FILE ...]
  python3 tools/iso.py check   <image.iso>
PATH is a disc path such as SLUS_209.98 or USR/DATA_CMN.AFS.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path
from typing import BinaryIO

ROOT = Path(__file__).resolve().parents[1]
S = 2048
UDF_FILE_ENTRY = 261
UDF_FID = 257
MAX_EXTENT = 0x3FFFFFFF & ~(S - 1)  # one UDF short_ad


def sectors(n: int) -> int:
    return (n + S - 1) // S


def crc16(data: bytes) -> int:
    """CRC-16/CCITT (polynomial 0x1021, initial 0), as UDF descriptor tags use."""
    crc = 0
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc


def tag_ok(s: bytes) -> bool:
    crc, crclen = struct.unpack_from("<HH", s, 8)
    return s[4] == (sum(s[0:4]) + sum(s[5:16])) & 0xFF and crc == crc16(s[16:16 + crclen])


def retag(s: bytearray) -> None:
    crclen = struct.unpack_from("<H", s, 10)[0]
    struct.pack_into("<H", s, 8, crc16(bytes(s[16:16 + crclen])))
    s[4] = (sum(s[0:4]) + sum(s[5:16])) & 0xFF


# ------------------------------------------------------------------ reading a disc image
class Image:
    def __init__(self, f: BinaryIO):
        self.f = f

    def read(self, lba: int, count: int = 1) -> bytes:
        self.f.seek(lba * S)
        return self.f.read(count * S)

    def iso_files(self) -> dict[str, dict]:
        """ISO9660 files: path -> {lba, size, record: [sector, offset]} (directories as 'dir/')."""
        pvd = self.read(16)
        if pvd[1:6] != b"CD001":
            raise SystemExit("no ISO9660 volume descriptor at sector 16")
        out: dict[str, dict] = {}

        def walk(lba: int, length: int, prefix: str) -> None:
            data = self.read(lba, sectors(length))
            i = 0
            while i < length:
                n = data[i]
                if n == 0:
                    i = (i // S + 1) * S
                    continue
                rec = data[i:i + n]
                elba, esize = struct.unpack_from("<I", rec, 2)[0], struct.unpack_from("<I", rec, 10)[0]
                name = rec[33:33 + rec[32]]
                if name not in (b"\0", b"\1"):
                    path = prefix + name.decode("latin-1").split(";")[0]
                    where = [lba + i // S, i % S]
                    if rec[25] & 2:
                        out[path + "/"] = {"lba": elba, "size": esize, "record": where}
                        walk(elba, esize, path + "/")
                    else:
                        out[path] = {"lba": elba, "size": esize, "record": where}
                i += n

        root = pvd[156:190]
        walk(struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0], "")
        return out

    def udf_files(self) -> dict[str, dict]:
        """UDF files: path -> {lba, size, entry (file entry sector)}; checks every tag it reads."""
        def desc(lba: int) -> bytes:
            s = self.read(lba)
            if not tag_ok(s):
                raise SystemExit(f"bad UDF descriptor tag checksum or CRC at sector {lba}")
            return s

        anchor = desc(256)
        vds, vds_len = struct.unpack_from("<II", anchor, 16)[1], struct.unpack_from("<I", anchor, 16)[0]
        part_start = fsd_lba = None
        for n in range(vds, vds + sectors(vds_len)):
            s = desc(n)
            tid = struct.unpack_from("<H", s, 0)[0]
            if tid == 5:
                part_start = struct.unpack_from("<I", s, 188)[0]
            elif tid == 6:
                fsd_lba = struct.unpack_from("<I", s, 252)[0]
            elif tid == 8:
                break
        fsd = desc(part_start + fsd_lba)
        out: dict[str, dict] = {}

        def entry(block: int) -> tuple[bytes, list[tuple[int, int]]]:
            s = desc(part_start + block)
            if struct.unpack_from("<H", s, 0)[0] != UDF_FILE_ENTRY or struct.unpack_from("<H", s, 34)[0] & 7:
                raise SystemExit(f"unsupported UDF file entry at sector {part_start + block}")
            l_ea, l_ad = struct.unpack_from("<II", s, 168)
            ads = [struct.unpack_from("<II", s, 176 + l_ea + k) for k in range(0, l_ad, 8)]
            return s, [(ln & 0x3FFFFFFF, part_start + pos) for ln, pos in ads]

        def walk(block: int, prefix: str) -> None:
            _, ads = entry(block)
            data = b"".join(self.read(lba, sectors(ln))[:ln] for ln, lba in ads)
            i = 0
            while i < len(data):
                if struct.unpack_from("<H", data, i)[0] != UDF_FID:
                    break
                chars, l_fi = data[i + 18], data[i + 19]
                icb_block = struct.unpack_from("<I", data, i + 24)[0]
                l_iu = struct.unpack_from("<H", data, i + 36)[0]
                raw = data[i + 38 + l_iu:i + 38 + l_iu + l_fi]
                name = raw[1:].decode("latin-1") if raw[:1] == b"\x08" else raw[1:].decode("utf-16-be")
                name = name.upper()  # UDF keeps mixed case; ISO9660 names are upper case
                if not tag_ok(data[i:i + ((38 + l_iu + l_fi + 3) & ~3)]):
                    raise SystemExit(f"bad UDF directory entry tag or CRC: {prefix}{name}")
                if not chars & 8:  # not the parent entry
                    if chars & 2:
                        out[prefix + name + "/"] = {"entry": part_start + icb_block}
                        walk(icb_block, prefix + name + "/")
                    else:
                        s, ads = entry(icb_block)
                        size = struct.unpack_from("<Q", s, 56)[0]
                        if len(ads) != 1:
                            raise SystemExit(f"UDF file {prefix + name} uses {len(ads)} extents")
                        if ads[0][0] != size:
                            raise SystemExit(f"UDF file {prefix + name}: length {size} but extent {ads[0][0]}")
                        out[prefix + name] = {"lba": ads[0][1], "size": size, "entry": part_start + icb_block}
                i += (38 + l_iu + l_fi + 3) & ~3

        walk(struct.unpack_from("<I", fsd, 404)[0], "")
        return out


def files_of(img: Image) -> list[dict]:
    """Every file, from both file systems, which must agree."""
    iso, udf = img.iso_files(), img.udf_files()
    paths = sorted(p for p in iso if not p.endswith("/"))
    if set(paths) != {p for p in udf if not p.endswith("/")}:
        raise SystemExit("ISO9660 and UDF list different files")
    files = []
    for p in paths:
        a, b = iso[p], udf[p]
        if (a["lba"], a["size"]) != (b["lba"], b["size"]):
            raise SystemExit(f"{p}: ISO9660 says sector {a['lba']} size {a['size']}, UDF {b['lba']} {b['size']}")
        files.append({"path": p, "lba": a["lba"], "size": a["size"], "record": a["record"], "entry": b["entry"]})
    files.sort(key=lambda x: x["lba"])
    for x, y in zip(files, files[1:]):
        if x["lba"] + sectors(x["size"]) > y["lba"]:
            raise SystemExit(f"{x['path']} overlaps {y['path']}")
    return files


# ------------------------------------------------------------------ extract
def extract(image: Path, out: Path) -> dict:
    out.mkdir(parents=True, exist_ok=True)
    total = image.stat().st_size // S
    meta_runs: list[list[int]] = []
    with image.open("rb") as f, (out / "iso_meta.bin").open("wb") as meta:
        img = Image(f)
        files = files_of(img)
        pos = 0

        def scan_gap(start: int, end: int) -> None:
            n = start
            while n < end:
                chunk = img.read(n, min(4096, end - n))
                for k in range(len(chunk) // S):
                    s = chunk[k * S:(k + 1) * S]
                    if s.count(0) != S:
                        if meta_runs and meta_runs[-1][0] + meta_runs[-1][1] == n + k:
                            meta_runs[-1][1] += 1
                        else:
                            meta_runs.append([n + k, 1])
                        meta.write(s)
                n += len(chunk) // S

        h = hashlib.sha256()
        for fe in files:
            scan_gap(pos, fe["lba"])
            dst = out / fe["path"]
            dst.parent.mkdir(parents=True, exist_ok=True)
            f.seek(fe["lba"] * S)
            left = fe["size"]
            with dst.open("wb") as w:
                while left:
                    b = f.read(min(left, 8 << 20))
                    w.write(b)
                    left -= len(b)
            slack = (-fe["size"]) % S
            if slack and f.read(slack).count(0) != slack:
                raise SystemExit(f"{fe['path']}: nonzero bytes after the end of the file")
            pos = fe["lba"] + sectors(fe["size"])
        scan_gap(pos, total)
        f.seek(0)
        while b := f.read(64 << 20):
            h.update(b)
    layout = {"image": image.name, "sha256": h.hexdigest(), "sectors": total,
              "files": files, "meta": meta_runs}
    (out / "iso.json").write_text(json.dumps(layout, indent=1) + "\n", encoding="utf-8")
    return layout


# ------------------------------------------------------------------ build
def plan(files: list[dict], sizes: dict[str, int], total: int) -> dict[str, int]:
    """New sector for every file (see the module docstring)."""
    runs: list[list[dict]] = []
    for fe in sorted(files, key=lambda x: x["lba"]):
        if runs and runs[-1][-1]["lba"] + sectors(runs[-1][-1]["size"]) == fe["lba"]:
            runs[-1].append(fe)
        else:
            runs.append([fe])
    lba: dict[str, int] = {}
    for k, run in enumerate(runs):
        if all(sectors(sizes[fe["path"]]) == sectors(fe["size"]) for fe in run):
            lba.update({fe["path"]: fe["lba"] for fe in run})
            continue
        need = sum(sectors(sizes[fe["path"]]) for fe in run)
        start = run[0]["lba"]
        if k == len(runs) - 1:
            start = run[-1]["lba"] + sectors(run[-1]["size"]) - need
        for fe in run:
            lba[fe["path"]] = start
            start += sectors(sizes[fe["path"]])
    placed = sorted((lba[fe["path"]], fe["path"]) for fe in files)
    for (a, p), (b, q) in zip(placed, placed[1:]):
        if a + sectors(sizes[p]) > b:
            raise SystemExit(f"no room: {p} would overlap {q}; the image cannot grow")
    return lba


def build(disc: Path, out: Path, overrides: dict[str, Path]) -> tuple[bool, str]:
    layout = json.loads((disc / "iso.json").read_text(encoding="utf-8"))
    files, total = layout["files"], layout["sectors"]
    src = {fe["path"]: overrides.get(fe["path"], disc / fe["path"]) for fe in files}
    for p, path in src.items():
        if not path.exists():
            raise SystemExit(f"missing {p}: expected {path}")
    sizes = {p: path.stat().st_size for p, path in src.items()}
    for p, n in sizes.items():
        if n > MAX_EXTENT:
            raise SystemExit(f"{p} is larger than one UDF extent ({MAX_EXTENT:,} bytes)")
    lba = plan(files, sizes, total)

    meta: dict[int, bytearray] = {}
    with (disc / "iso_meta.bin").open("rb") as m:
        for start, count in layout["meta"]:
            for n in range(start, start + count):
                meta[n] = bytearray(m.read(S))
    for p in src:
        hit = [n for n in meta if lba[p] <= n < lba[p] + sectors(sizes[p])]
        if hit or lba[p] + sectors(sizes[p]) > total:
            raise SystemExit(f"{p} would overwrite disc metadata (sectors {hit[:4]})")
    vds = struct.unpack_from("<I", meta[256], 20)[0]  # anchor -> main volume descriptor sequence
    part_start = next(struct.unpack_from("<I", meta[n], 188)[0] for n in range(vds, vds + 16)
                      if n in meta and struct.unpack_from("<H", meta[n], 0)[0] == 5)
    for fe in files:
        p, new_lba, size = fe["path"], lba[fe["path"]], sizes[fe["path"]]
        if (new_lba, size) == (fe["lba"], fe["size"]):
            continue
        sec, off = fe["record"]
        struct.pack_into("<I", meta[sec], off + 2, new_lba)
        struct.pack_into(">I", meta[sec], off + 6, new_lba)
        struct.pack_into("<I", meta[sec], off + 10, size)
        struct.pack_into(">I", meta[sec], off + 14, size)
        e = meta[fe["entry"]]
        l_ea = struct.unpack_from("<I", e, 168)[0]
        struct.pack_into("<QQ", e, 56, size, sectors(size))
        struct.pack_into("<II", e, 176 + l_ea, size, new_lba - part_start)
        retag(e)

    items = sorted([(n, "meta", n) for n in meta] + [(lba[p], "file", p) for p in src])
    h = hashlib.sha256()
    out.parent.mkdir(parents=True, exist_ok=True)
    zeros = bytes(8 << 20)
    with out.open("wb") as w:
        def emit(b: bytes) -> None:
            w.write(b)
            h.update(b)

        def pad_to(sector: int) -> None:
            gap = sector * S - w.tell()
            while gap > 0:
                emit(zeros[:min(gap, len(zeros))])
                gap -= min(gap, len(zeros))

        for at, kind, what in items:
            pad_to(at)
            if kind == "meta":
                emit(bytes(meta[what]))
                continue
            with src[what].open("rb") as r:
                while b := r.read(8 << 20):
                    emit(b)
            emit(bytes((-sizes[what]) % S))
        pad_to(total)
    same = h.hexdigest() == layout["sha256"]
    return same, h.hexdigest()


# ------------------------------------------------------------------ commands
def cmd_extract(args) -> None:
    out = Path(args.out) if args.out else ROOT / "assets" / "disc"
    layout = extract(Path(args.image), out)
    print(f"{args.image}: {len(layout['files'])} files, {sum(c for _, c in layout['meta'])} metadata sectors -> {out}")


def cmd_build(args) -> None:
    overrides = {}
    for o in args.files:
        path, _, file = o.partition("=")
        overrides[path.replace("\\", "/")] = Path(file)
    same, digest = build(Path(args.disc), Path(args.out), overrides)
    print(f"{args.out}: sha256 {digest[:16]}; {'identical to the original' if same else 'modified'}")


def cmd_check(args) -> None:
    with open(args.image, "rb") as f:
        files = files_of(Image(f))
    print(f"{args.image}: {len(files)} files; ISO9660 and UDF agree, all UDF tags valid, no overlaps")


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("extract"); s.add_argument("image"); s.add_argument("out", nargs="?"); s.set_defaults(fn=cmd_extract)
    s = sub.add_parser("build"); s.add_argument("disc"); s.add_argument("out"); s.add_argument("files", nargs="*")
    s.set_defaults(fn=cmd_build)
    s = sub.add_parser("check"); s.add_argument("image"); s.set_defaults(fn=cmd_check)
    args = p.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
