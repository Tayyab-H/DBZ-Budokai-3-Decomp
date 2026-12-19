"""Extract and rebuild the game's texture sets (#AMT) as PNG images.

Every texture in the game (3,482 .amt files, 22,463 textures) is stored ready for the PS2's
Graphics Synthesizer (GS): 4-bit or 8-bit palette indices with a palette of 32-bit colours,
or (two textures) 32-bit colour.

File layout (all little-endian):
  0x00  "#AMT", 0x20 (header size), 0, version (0, 1 or 2)
  0x10  slot count n, slot table offset (0x20), a word whose role is unknown (usually 0), 0
  0x20  n slots: offset of a 0x30-byte texture record, or 0 for an empty slot
  record:
    +0x00  texture id                     +0x04  flags (0x21, 0x61, 0x1, 0x80000001; role unknown)
    +0x08  GS pixel format: 0x14 PSMT4 (4-bit indices), 0x13 PSMT8 (8-bit), 0x00 PSMCT32
    +0x0C  u16 TW, u16 TH (GS log2 size fields; not always the rounded-up size)
    +0x10  u16 width, u16 height
    +0x14  pixel data offset, pixel data size (width * height * bits / 8)
    +0x1C  1 (0 for 32-bit textures), 0
    +0x24  palette offset, palette size (64 for 16 colours, 1024 for 256, 0 for none)
    +0x2C  0xFFB8 (all textures; role unknown)

Pixels are stored in rows, not in the GS's swizzled block order; 4-bit pixels hold the left
pixel in the low nibble. Colours are R, G, B, A bytes, with the PS2 convention that alpha 0x80
is opaque (some palettes use values up to 0xFF). A 256-colour palette is stored in the order the
GS reads it (CSMODE 1): entries 8-15 and 16-23 of every 32 are swapped. The PNGs show the
palette in index order, so colour i in the PNG is the colour of pixel value i.

`extract` writes each texture as a PNG (palette PNGs for 4-bit and 8-bit textures, so a paint
program keeps the indices) and textures.json. PNG alpha is the game's alpha doubled (0x80 and
above -> 255). `pack` writes edited PNGs back into the .amt, in place: an edited image must keep
its width and height; a palette PNG keeps its indices; a true-colour PNG is mapped onto the
texture's palette (colours already in it keep their index, new colours take indices that no
pixel uses any more; more colours than the palette holds is an error). Palette entries whose
displayed colour did not change keep their exact original bytes, so an unedited set rebuilds
byte-identically and alpha values above 0x80 survive.

Not yet supported: changing a texture's size or format (the TW/TH fields and how the game
places textures in GS memory are not understood yet).

Usage:
  python3 tools/assets/amt.py list    <file.amt>
  python3 tools/assets/amt.py extract [<file.amt> or directories ...]   (default: assets/)
        -> assets/converted/<ARCHIVE>/<path>/<name>.textures/NN.png + textures.json
  python3 tools/assets/amt.py pack    <dir.textures> [--out FILE]
        (default: writes the .amt back where it was extracted from)
  python3 tools/assets/amt.py verify  [<files or directories> ...]   (default: assets/)
        every texture to PNG and back in memory; the file must come back identical
"""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import png  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
ASSETS = ROOT / "assets"
OUT = ASSETS / "converted"
PSMT4, PSMT8, PSMCT32 = 0x14, 0x13, 0x00
BITS = {PSMT4: 4, PSMT8: 8, PSMCT32: 32}
FORMAT_NAME = {PSMT4: "4-bit", PSMT8: "8-bit", PSMCT32: "32-bit"}


@dataclass
class Texture:
    slot: int
    record: int          # offset of the record
    id: int
    flags: int
    psm: int
    tw: int
    th: int
    width: int
    height: int
    pixel_offset: int
    pixel_size: int
    palette_offset: int
    palette_size: int

    @property
    def colours(self) -> int:
        return self.palette_size // 4


def parse(d: bytes) -> list[Texture]:
    if d[:4] != b"#AMT" or len(d) < 0x20:
        raise ValueError("not an #AMT file")
    n, table = struct.unpack_from("<2I", d, 0x10)
    out = []
    for slot, rec in enumerate(struct.unpack_from(f"<{n}I", d, table)):
        if not rec:
            continue
        tid, flags, psm, tw, th, w, h, po, ps, _, _, co, cs, _ = struct.unpack_from("<3I4H7I", d, rec)
        if psm not in BITS:
            raise ValueError(f"slot {slot}: unknown pixel format 0x{psm:X}")
        if ps != w * h * BITS[psm] // 8 or po + ps > len(d) or co + cs > len(d):
            raise ValueError(f"slot {slot}: pixel or palette data out of place")
        if cs not in ({PSMT4: 64, PSMT8: 1024, PSMCT32: 0}[psm],):
            raise ValueError(f"slot {slot}: palette size {cs} does not fit the format")
        out.append(Texture(slot, rec, tid, flags, psm, tw, th, w, h, po, ps, co, cs))
    return out


def csm1(i: int) -> int:
    """Index order of a 256-colour palette as the GS reads it (CSMODE 1); its own inverse."""
    return (i & ~0x18) | ((i & 0x08) << 1) | ((i & 0x10) >> 1)


def show(c: bytes | tuple) -> tuple[int, int, int, int]:
    r, g, b, a = c
    return (r, g, b, 255 if a >= 0x80 else a * 2)


def unshow(c: tuple) -> bytes:
    r, g, b, a = c
    return bytes((r, g, b, 0x80 if a == 255 else a // 2))


def palette_raw(d: bytes, t: Texture) -> list[bytes]:
    """The palette in pixel-value order, as raw 4-byte entries."""
    raw = [d[t.palette_offset + 4 * i:t.palette_offset + 4 * i + 4] for i in range(t.colours)]
    return [raw[csm1(i)] for i in range(256)] if t.psm == PSMT8 else raw


def indices(d: bytes, t: Texture) -> list[int]:
    pix = d[t.pixel_offset:t.pixel_offset + t.pixel_size]
    if t.psm == PSMT8:
        return list(pix)
    out = []
    for b in pix:
        out += (b & 15, b >> 4)
    return out


def to_png(d: bytes, t: Texture) -> bytes:
    if t.psm == PSMCT32:
        pix = d[t.pixel_offset:t.pixel_offset + t.pixel_size]
        return png.write_rgba(t.width, t.height, [show(pix[i:i + 4]) for i in range(0, len(pix), 4)])
    pal = [show(c) for c in palette_raw(d, t)]
    return png.write_indexed(t.width, t.height, indices(d, t), pal, 4 if t.psm == PSMT4 else 8)


def from_png(d: bytes, t: Texture, data: bytes) -> tuple[bytes, bytes | None]:
    """New pixel bytes and palette bytes (stored order) for texture t from a PNG."""
    img = png.read(data)
    if (img.width, img.height) != (t.width, t.height):
        raise ValueError(f"the image is {img.width}x{img.height}; the texture is {t.width}x{t.height} "
                         "(changing a texture's size is not supported yet)")
    if t.psm == PSMCT32:
        pixels = img.pixels if img.palette is None else [img.palette[i] for i in img.pixels]
        old = d[t.pixel_offset:t.pixel_offset + t.pixel_size]
        out = bytearray()
        for k, p in enumerate(pixels):
            raw = old[4 * k:4 * k + 4]
            out += raw if show(raw) == tuple(p) else unshow(p)
        return bytes(out), None
    n = t.colours
    old = palette_raw(d, t)
    if img.palette is not None and len(img.palette) <= n and max(img.pixels, default=0) < len(img.palette):
        new_idx = img.pixels
        pal = [old[i] if i >= len(img.palette) or show(old[i]) == img.palette[i] else unshow(img.palette[i])
               for i in range(n)]
    else:
        pixels = [tuple(p) for p in (img.pixels if img.palette is None else [img.palette[i] for i in img.pixels])]
        shown = [show(c) for c in old]
        first: dict = {}
        for i, c in enumerate(shown):
            first.setdefault(c, i)
        # unchanged pixels keep their index (palettes repeat colours); others take a palette
        # entry of their colour, or a new entry in an index no pixel uses any more
        new_idx = [i if shown[i] == p else first.get(p, -1) for i, p in zip(indices(d, t), pixels)]
        used = set(new_idx)
        free = [i for i in range(n) if i not in used]
        pal, slot_of = list(old), {}
        for k, p in enumerate(pixels):
            if new_idx[k] >= 0:
                continue
            if p not in slot_of:
                if not free:
                    free = merge_repeats(new_idx, shown, n)
                if not free:
                    raise ValueError(f"the image has {len(set(pixels))} colours; this texture's palette holds {n}")
                slot_of[p] = free.pop(0)
                pal[slot_of[p]] = unshow(p)
                shown[slot_of[p]] = p
            new_idx[k] = slot_of[p]
        if any(shown[i] != p for i, p in zip(new_idx, pixels)):
            raise ValueError("internal error: the colours do not map back")   # safety net
    if t.psm == PSMT8:
        pal = [pal[csm1(i)] for i in range(256)]
        pix = bytes(new_idx)
    else:
        pix = bytes(new_idx[i] | (new_idx[i + 1] << 4) for i in range(0, len(new_idx), 2))
    return pix, b"".join(pal)


def merge_repeats(idx: list[int], shown: list[tuple], n: int) -> list[int]:
    """Point pixels of a repeated palette colour at its first entry; return the freed indices."""
    first: dict = {}
    for i in sorted(set(i for i in idx if i >= 0)):
        first.setdefault(shown[i], i)
    for k, i in enumerate(idx):
        if i >= 0:
            idx[k] = first[shown[i]]
    used = set(idx)
    return [i for i in range(n) if i not in used]


def patch(d: bytes, t: Texture, pix: bytes, pal: bytes | None) -> bytes:
    b = bytearray(d)
    b[t.pixel_offset:t.pixel_offset + t.pixel_size] = pix
    if pal is not None:
        b[t.palette_offset:t.palette_offset + t.palette_size] = pal
    return bytes(b)


# ------------------------------------------------------------------ files
def sha1(d: bytes) -> str:
    return hashlib.sha1(d).hexdigest()


def rel(p: Path) -> str:
    try:
        return p.resolve().relative_to(ASSETS.resolve()).as_posix()
    except ValueError:
        return str(p.resolve())


def from_rel(s: str) -> Path:
    p = Path(s)
    return p if p.is_absolute() else ASSETS / p


def amt_files(paths: list[Path]):
    for p in paths:
        for f in (sorted(p.rglob("*.amt")) if p.is_dir() else [p]):
            if OUT not in f.parents:
                yield f


def extract(path: Path, out: Path | None = None) -> Path:
    d = path.read_bytes()
    textures = parse(d)
    if out is None:
        r = Path(rel(path))
        out = OUT / r.parent / (r.stem + ".textures") if not r.is_absolute() else path.with_suffix(".textures")
    out.mkdir(parents=True, exist_ok=True)
    width = max(2, len(str(max((t.slot for t in textures), default=0))))
    rows = []
    for t in textures:
        name = f"{t.slot:0{width}}.png"
        data = to_png(d, t)
        (out / name).write_bytes(data)
        rows.append({"slot": t.slot, "png": name, "id": t.id, "format": FORMAT_NAME[t.psm],
                     "width": t.width, "height": t.height, "flags": f"0x{t.flags:X}", "png_sha1": sha1(data)})
    manifest = {"format": "#AMT texture set", "amt": rel(path), "amt_sha1": sha1(d), "textures": rows}
    (out / "textures.json").write_text(json.dumps(manifest, indent=1) + "\n", encoding="utf-8")
    return out


def pack(src: Path) -> tuple[bytes, list[str], Path]:
    m = json.loads((src / "textures.json").read_text(encoding="utf-8"))
    path = from_rel(m["amt"])
    d = path.read_bytes()
    by_slot = {t.slot: t for t in parse(d)}
    changed = []
    for row in m["textures"]:
        p = src / row["png"]
        if not p.exists():
            continue
        data = p.read_bytes()
        if sha1(data) == row["png_sha1"]:
            continue
        t = by_slot[row["slot"]]
        try:
            d = patch(d, t, *from_png(d, t, data))
        except ValueError as e:
            raise SystemExit(f"{p}: {e}")
        changed.append(row["png"])
    return d, changed, path


def cmd_list(args) -> None:
    path = Path(args.file)
    d = path.read_bytes()
    textures = parse(d)
    print(f"{path}: version {d[12]}, {len(textures)} textures")
    for t in textures:
        print(f"  slot {t.slot:3}  id {t.id:4}  {FORMAT_NAME[t.psm]:6}  {t.width:4}x{t.height:<4}  "
              f"TW/TH {t.tw}/{t.th}  flags 0x{t.flags:X}")


def cmd_extract(args) -> None:
    n = 0
    for f in amt_files([Path(p) for p in args.files] or [ASSETS]):
        out = extract(f)
        n += 1
        if args.files:
            print(f"{f} -> {out}")
    print(f"{n} texture set(s) extracted")


def cmd_pack(args) -> None:
    src = Path(args.dir)
    d, changed, path = pack(src)
    same = path.read_bytes() == d
    if args.out:
        path = Path(args.out)
    path.write_bytes(d)
    print(f"{path}: {'identical to the file it came from' if same else 'modified'}"
          + (": " + ", ".join(changed) if changed else ""))


def cmd_verify(args) -> None:
    ok = bad = textures = 0
    for f in amt_files([Path(p) for p in args.paths] or [ASSETS]):
        d = f.read_bytes()
        try:
            out = d
            for t in parse(d):
                # through PNG and back, starting from a copy with this texture's data cleared, so
                # nothing can survive except through the PNG
                blank = patch(out, t, bytes(t.pixel_size), None)
                out = patch(out, t, *from_png(blank if t.psm == PSMCT32 else out, t, to_png(out, t)))
                textures += 1
            same = out == d
        except ValueError as e:
            same = False
            print(f"{f}: {e}")
        if same:
            ok += 1
        else:
            bad += 1
            print(f"{f}: DOES NOT round-trip")
    print(f"{ok}/{ok + bad} texture sets go through PNG and back byte-identically ({textures} textures)")
    if bad:
        sys.exit(1)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("list"); s.add_argument("file"); s.set_defaults(fn=cmd_list)
    s = sub.add_parser("extract"); s.add_argument("files", nargs="*"); s.set_defaults(fn=cmd_extract)
    s = sub.add_parser("pack"); s.add_argument("dir"); s.add_argument("--out"); s.set_defaults(fn=cmd_pack)
    s = sub.add_parser("verify"); s.add_argument("paths", nargs="*"); s.set_defaults(fn=cmd_verify)
    args = ap.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
