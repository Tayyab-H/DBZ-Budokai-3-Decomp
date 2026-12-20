"""Extract and rebuild the game's AFS archives (ADX_USA.AFS, DATA_CMN.AFS, DATA_USA.AFS).

AFS is CRI's container: "AFS\\0", an entry count, then one (offset, size) pair per entry. The
game's archives carry no file names; the game addresses entries by index. Their layout follows
one rule, which `pack` reproduces so an unmodified extraction rebuilds byte-identically:

  * the header area is 0x80000 bytes (zero-filled); entry data starts right after it;
  * each entry starts where the previous one ended, rounded up to 2048 bytes; empty entries
    take no space and point at the next entry's offset; padding is zero;
  * the header's last 8 bytes are the (unused) file-name directory pointer: offset
    = last entry's offset + max(2048, its size rounded up to 2048), size 0;
  * the file ends at the last entry's end, rounded up to 2048.

Usage:
  python3 tools/assets/afs.py list    <archive.AFS>
  python3 tools/assets/afs.py extract <archive.AFS> [<out_dir>]   (default assets/<ARCHIVE>/)
  python3 tools/assets/afs.py pack    <dir> <out.AFS>              (uses <dir>/afs.json;
                                                                    unpacked bundles <n>.d/ win)
  python3 tools/assets/afs.py verify  <archive.AFS>                (rebuild in memory, compare)

`extract` writes one file per entry, <index>.<ext> with the extension taken from the content
(see `extension`), and afs.json, which lists the files in archive order. To mod an archive,
replace or edit files (sizes may change) and `pack` the directory.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path
from typing import BinaryIO, Iterator

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
ALIGN = 0x800
HEADER_SIZE = 0x80000


def roundup(n: int, a: int = ALIGN) -> int:
    return (n + a - 1) // a * a


def read_toc(f: BinaryIO) -> list[tuple[int, int]]:
    f.seek(0)
    magic, n = struct.unpack("<4sI", f.read(8))
    if magic != b"AFS\0":
        raise SystemExit(f"not an AFS archive (magic {magic!r})")
    raw = f.read(8 * n)
    return [struct.unpack_from("<II", raw, 8 * i) for i in range(n)]


def extension(head: bytes, next_head: bytes) -> str:
    """File extension for an entry, from its first bytes (and the next entry's, for sound banks)."""
    if head[:1] == b"#" and head[1:4].isalnum():
        return head[1:4].decode("ascii").lower()            # Dimps engine chunk: #AMB, #AMT, #SPX ...
    if head[:2] == b"\x80\x00" and head[4:5] in (b"\x03", b"\x04"):
        return "adx"                                         # CRI ADX audio
    if head[:4] == b"\x00\x00\x01\xba":
        return "sfd"                                         # CRI Sofdec (MPEG program stream)
    if head[:8] == b"IECSsreV":                             # Sony SDK sound data (SCEIVers first)
        return "sq" if head[16:24] == b"IECSuqeS" else "hd"  # sequence, or sound bank header
    if next_head[:8] == b"IECSsreV" and next_head[16:24] == b"IECSdaeH":
        return "bd"                                          # Sony sound bank body (its samples)
    if head[:4] == b"PS2D":
        return "ps2d"
    return "bin"


def layout(sizes: list[int]) -> tuple[list[tuple[int, int]], int, int]:
    """Entry (offset, size) pairs, the directory-pointer offset, and the file size."""
    toc, cur = [], HEADER_SIZE
    for s in sizes:
        toc.append((cur, s))
        cur += roundup(s)
    last_off, last_size = toc[-1] if toc else (HEADER_SIZE, 0)
    return toc, last_off + max(ALIGN, roundup(last_size)), cur


def build(sizes: list[int], chunks: Iterator[bytes]) -> Iterator[bytes]:
    """The archive's bytes, given entry sizes and an iterator yielding each entry's data in order."""
    toc, dir_ptr, _ = layout(sizes)
    n = len(sizes)
    if 8 + 8 * n + 8 > HEADER_SIZE - 8:
        raise SystemExit(f"{n} entries do not fit the 0x{HEADER_SIZE:X}-byte header")
    hdr = bytearray(HEADER_SIZE)
    struct.pack_into("<4sI", hdr, 0, b"AFS\0", n)
    for i, (o, s) in enumerate(toc):
        struct.pack_into("<II", hdr, 8 + 8 * i, o, s)
    struct.pack_into("<II", hdr, HEADER_SIZE - 8, dir_ptr, 0)
    yield bytes(hdr)
    for s in sizes:
        data = next(chunks)
        if len(data) != s:
            raise SystemExit("entry size changed while packing")
        yield data
        yield b"\0" * (roundup(s) - s)


def entries_from_archive(f: BinaryIO, toc: list[tuple[int, int]]) -> Iterator[bytes]:
    for o, s in toc:
        f.seek(o)
        yield f.read(s)


def sha1_of(chunks: Iterator[bytes]) -> str:
    h = hashlib.sha1()
    for c in chunks:
        h.update(c)
    return h.hexdigest()


def file_sha1(path: Path) -> str:
    h = hashlib.sha1()
    with path.open("rb") as f:
        while b := f.read(1 << 20):
            h.update(b)
    return h.hexdigest()


def cmd_list(args) -> None:
    with open(args.archive, "rb") as f:
        toc = read_toc(f)
        heads = []
        for o, s in toc:
            f.seek(o)
            heads.append(f.read(min(s, 24)))
    for i, (o, s) in enumerate(toc):
        ext = extension(heads[i], heads[i + 1] if i + 1 < len(toc) else b"") if s else "(empty)"
        print(f"{i:5}  0x{o:08X}  {s:10,}  {ext}")


def cmd_extract(args) -> None:
    src = Path(args.archive)
    out = Path(args.out) if args.out else ROOT / "assets" / src.stem.upper()
    files = extract(src, out)
    print(f"{src.name}: {sum(1 for x in files if x)} files ({files.count(None)} empty entries) -> {out}")


def extract(src: Path, out: Path) -> list[str | None]:
    """Write every entry of archive src into out, plus afs.json; returns the file names."""
    out.mkdir(parents=True, exist_ok=True)
    with src.open("rb") as f:
        toc = read_toc(f)
        heads = []
        for o, s in toc:
            f.seek(o)
            heads.append(f.read(min(s, 24)))
        width = max(4, len(str(len(toc) - 1)))
        files = []
        for i, (o, s) in enumerate(toc):
            if s == 0:
                files.append(None)
                continue
            name = f"{i:0{width}}.{extension(heads[i], heads[i + 1] if i + 1 < len(toc) else b'')}"
            f.seek(o)
            (out / name).write_bytes(f.read(s))
            files.append(name)
    manifest = {"archive": src.name, "sha1": file_sha1(src), "entries": files}
    (out / "afs.json").write_text(json.dumps(manifest, indent=0) + "\n", encoding="utf-8")
    return files


def pack(d: Path, out: Path) -> bool:
    """Rebuild the archive extracted in d into out; True if it equals the original. An AMB entry
    whose bundle was unpacked (<index>.d/ next to <index>.amb) is rebuilt from that directory."""
    import amb
    manifest = json.loads((d / "afs.json").read_text(encoding="utf-8"))
    names = manifest["entries"]
    bundles = {n: amb.pack(d / (n[:-4] + ".d")) for n in names
               if n and n.endswith(".amb") and (d / (n[:-4] + ".d") / "amb.json").exists()}
    sizes = [len(bundles[n]) if n in bundles else (d / n).stat().st_size if n else 0 for n in names]
    chunks = (bundles[n] if n in bundles else (d / n).read_bytes() if n else b"" for n in names)
    h = hashlib.sha1()
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("wb") as f:
        for c in build(sizes, chunks):
            f.write(c)
            h.update(c)
    return h.hexdigest() == manifest.get("sha1")


def cmd_pack(args) -> None:
    out = Path(args.out)
    same = pack(Path(args.dir), out)
    print(f"{out}: {out.stat().st_size:,} bytes ({'identical to the original' if same else 'modified'})")


def cmd_verify(args) -> None:
    src = Path(args.archive)
    with src.open("rb") as f:
        toc = read_toc(f)
        rebuilt = sha1_of(build([s for _, s in toc], entries_from_archive(f, toc)))
        expect = layout([s for _, s in toc])[0]
    ok = rebuilt == file_sha1(src) and expect == toc
    print(f"{src.name}: {'rebuilds byte-identically' if ok else 'DOES NOT rebuild identically'}")
    if not ok:
        sys.exit(1)


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("list"); s.add_argument("archive"); s.set_defaults(fn=cmd_list)
    s = sub.add_parser("extract"); s.add_argument("archive"); s.add_argument("out", nargs="?"); s.set_defaults(fn=cmd_extract)
    s = sub.add_parser("pack"); s.add_argument("dir"); s.add_argument("out"); s.set_defaults(fn=cmd_pack)
    s = sub.add_parser("verify"); s.add_argument("archive"); s.set_defaults(fn=cmd_verify)
    args = p.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
