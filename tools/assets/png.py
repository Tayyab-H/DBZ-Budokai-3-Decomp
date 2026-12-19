"""Minimal PNG reading and writing for the asset tools (no third-party packages).

write_indexed: palette PNG (PLTE + tRNS), 4- or 8-bit indices, so paint programs keep the
indices and palette order. write_rgba: 8-bit RGBA. read: any non-interlaced 8-bit-or-less PNG
(grey, grey+alpha, RGB, RGBA, palette) into an Image whose palette is set for palette PNGs.
"""
from __future__ import annotations

import struct
import zlib
from dataclasses import dataclass

SIGNATURE = b"\x89PNG\r\n\x1a\n"


@dataclass
class Image:
    width: int
    height: int
    pixels: list                      # palette indices (palette PNGs) or (r, g, b, a) tuples
    palette: list | None = None       # [(r, g, b, a)] for palette PNGs


def _chunk(tag: bytes, body: bytes) -> bytes:
    return struct.pack(">I", len(body)) + tag + body + struct.pack(">I", zlib.crc32(tag + body))


def _png(width: int, height: int, depth: int, colour: int, rows: list[bytes], extra: bytes = b"") -> bytes:
    raw = b"".join(b"\0" + r for r in rows)
    return (SIGNATURE + _chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, depth, colour, 0, 0, 0))
            + extra + _chunk(b"IDAT", zlib.compress(raw, 9)) + _chunk(b"IEND", b""))


def write_indexed(width: int, height: int, indices, palette: list[tuple[int, int, int, int]],
                  depth: int = 8) -> bytes:
    rows = []
    for y in range(height):
        line = indices[y * width:(y + 1) * width]
        if depth == 4:
            line = list(line) + [0] * (width & 1)
            rows.append(bytes((line[i] << 4) | line[i + 1] for i in range(0, len(line), 2)))
        else:
            rows.append(bytes(line))
    plte = _chunk(b"PLTE", b"".join(bytes(c[:3]) for c in palette))
    alpha = bytes(c[3] for c in palette)
    trns = _chunk(b"tRNS", alpha.rstrip(b"\xff")) if alpha.rstrip(b"\xff") else b""
    return _png(width, height, depth, 3, rows, plte + trns)


def write_rgba(width: int, height: int, pixels) -> bytes:
    rows = [b"".join(bytes(p) for p in pixels[y * width:(y + 1) * width]) for y in range(height)]
    return _png(width, height, 8, 6, rows)


def _paeth(a: int, b: int, c: int) -> int:
    p = a + b - c
    pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
    return a if pa <= pb and pa <= pc else b if pb <= pc else c


def read(data: bytes) -> Image:
    if data[:8] != SIGNATURE:
        raise ValueError("not a PNG file")
    o, idat, plte, trns, head = 8, bytearray(), b"", b"", None
    while o < len(data):
        n, tag = struct.unpack_from(">I4s", data, o)
        body = data[o + 8:o + 8 + n]
        o += 12 + n
        if tag == b"IHDR":
            head = struct.unpack(">IIBBBBB", body)
        elif tag == b"PLTE":
            plte = body
        elif tag == b"tRNS":
            trns = body
        elif tag == b"IDAT":
            idat += body
        elif tag == b"IEND":
            break
    if head is None:
        raise ValueError("PNG without a header")
    w, h, depth, colour, _, _, interlace = head
    if interlace:
        raise ValueError("interlaced PNGs are not supported; save without interlacing")
    if depth > 8:
        raise ValueError("16-bit PNGs are not supported; save as 8-bit")
    channels = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[colour]
    bpp = max(1, channels * depth // 8)
    stride = (w * channels * depth + 7) // 8
    raw = zlib.decompress(bytes(idat))
    rows, prev, p = [], bytearray(stride), 0
    for _ in range(h):
        f, line = raw[p], bytearray(raw[p + 1:p + 1 + stride])
        p += 1 + stride
        if f == 1:
            for i in range(bpp, stride):
                line[i] = (line[i] + line[i - bpp]) & 255
        elif f == 2:
            for i in range(stride):
                line[i] = (line[i] + prev[i]) & 255
        elif f == 3:
            for i in range(stride):
                line[i] = (line[i] + ((line[i - bpp] if i >= bpp else 0) + prev[i]) // 2) & 255
        elif f == 4:
            for i in range(stride):
                a = line[i - bpp] if i >= bpp else 0
                c = prev[i - bpp] if i >= bpp else 0
                line[i] = (line[i] + _paeth(a, prev[i], c)) & 255
        rows.append(line)
        prev = line

    def samples(line: bytearray) -> list[int]:
        if depth == 8:
            return list(line)
        per, mask = 8 // depth, (1 << depth) - 1
        return [(line[i // per] >> (8 - depth * (i % per + 1))) & mask for i in range(w * channels)]

    scale = 255 // ((1 << depth) - 1)
    if colour == 3:
        pal = [(plte[3 * i], plte[3 * i + 1], plte[3 * i + 2], trns[i] if i < len(trns) else 255)
               for i in range(len(plte) // 3)]
        return Image(w, h, [v for r in rows for v in samples(r)[:w]], pal)
    pixels = []
    key = struct.unpack(">3H", trns) if colour == 2 and len(trns) == 6 else \
        struct.unpack(">H", trns) if colour == 0 and len(trns) == 2 else None
    for r in rows:
        s = samples(r)
        for x in range(w):
            v = s[x * channels:(x + 1) * channels]
            if colour == 0:
                g = v[0] * scale
                pixels.append((g, g, g, 0 if key and v[0] == key[0] else 255))
            elif colour == 4:
                pixels.append((v[0], v[0], v[0], v[1]))
            elif colour == 2:
                pixels.append((v[0], v[1], v[2], 0 if key and tuple(v) == key else 255))
            else:
                pixels.append(tuple(v))
    return Image(w, h, pixels)
