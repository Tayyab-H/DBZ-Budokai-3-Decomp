"""Read and write 16-bit PCM WAV files with an optional loop, for the audio tools.

A loop is stored the standard way, as one forward loop in a RIFF `smpl` chunk (start and end
sample, both inclusive), which audio editors and samplers read and keep. media.py writes the same
chunk when it converts the game's music.
"""
from __future__ import annotations

import struct
from array import array
from dataclasses import dataclass
from pathlib import Path


@dataclass
class Wav:
    rate: int
    channels: int
    samples: array            # interleaved signed 16-bit samples ('h')
    loop: tuple[int, int] | None = None   # (first sample, last sample), inclusive

    @property
    def frames(self) -> int:
        return len(self.samples) // self.channels

    def channel(self, c: int) -> array:
        return self.samples[c::self.channels]


def read(path: Path) -> Wav:
    d = Path(path).read_bytes()
    if d[:4] != b"RIFF" or d[8:12] != b"WAVE":
        raise ValueError(f"{path}: not a WAV file")
    fmt = data = None
    loop = None
    o = 12
    while o + 8 <= len(d):
        cid, size = d[o:o + 4], struct.unpack_from("<I", d, o + 4)[0]
        body = d[o + 8:o + 8 + size]
        if cid == b"fmt ":
            fmt = struct.unpack_from("<HHIIHH", body, 0)
        elif cid == b"data":
            data = body
        elif cid == b"smpl" and len(body) >= 36:
            if struct.unpack_from("<I", body, 28)[0] >= 1 and len(body) >= 60:
                start, end = struct.unpack_from("<II", body, 44)
                loop = (start, end)
        o += 8 + size + (size & 1)
    if fmt is None or data is None:
        raise ValueError(f"{path}: missing fmt or data chunk")
    tag, channels, rate, _, _, bits = fmt
    if tag not in (1, 0xFFFE) or bits != 16:
        raise ValueError(f"{path}: must be 16-bit PCM (found format {tag}, {bits} bits); "
                         "convert it first, e.g. ffmpeg -i in.wav -c:a pcm_s16le out.wav")
    samples = array("h")
    samples.frombytes(data[:len(data) // (2 * channels) * 2 * channels])
    return Wav(rate, channels, samples, loop)


def write(path: Path, w: Wav) -> None:
    pcm = w.samples.tobytes()
    out = bytearray(b"RIFF\0\0\0\0WAVE")
    out += b"fmt " + struct.pack("<IHHIIHH", 16, 1, w.channels, w.rate, w.rate * 2 * w.channels,
                                 2 * w.channels, 16)
    out += b"data" + struct.pack("<I", len(pcm)) + pcm
    if len(pcm) & 1:
        out += b"\0"
    if w.loop:
        smpl = struct.pack("<9I", 0, 0, round(1e9 / w.rate), 60, 0, 0, 0, 1, 0)
        smpl += struct.pack("<6I", 0, 0, w.loop[0], w.loop[1], 0, 0)
        out += b"smpl" + struct.pack("<I", len(smpl)) + smpl
    struct.pack_into("<I", out, 4, len(out) - 8)
    Path(path).write_bytes(bytes(out))
