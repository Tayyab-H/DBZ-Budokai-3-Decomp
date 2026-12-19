"""Make ADX audio the way the game's own files are made, loops included.

The game plays CRI ADX (4-bit ADPCM, 32 samples per 18-byte frame per channel). 4,495 of the 4,540
sounds in ADX_USA.AFS use the version-4 layout below, which `check` verifies and `encode` writes;
the other 45 are one-shots in version 3, identical except that their data starts at 0x24.

  0x00  0x80 0x00, u16 data offset - 4, 3 (encoding), 18 (frame bytes), 4 (bits), channels
  0x08  u32 sample rate, u32 sample count, u16 500 (high-pass cut-off), 4 (version), 0 (flags)
  0x14  zero
  0x20  looping files only: u16 alignment samples, u16 1, u32 1, loop start sample,
        loop start byte, loop end sample (exclusive), loop end byte
  ....  zero up to "(c)CRI", which ends exactly where the frames begin
  data  ceil(samples / 32) frames, channels interleaved per frame
  tail  an end frame: 0x8001, u16 count of the zero bytes that follow

  One-shot sounds (effects, voices): data at 0x28, an 18-byte end frame.
  Looping sounds (the 60 music tracks):
  * the stream starts with `alignment` silent samples so the loop start is a multiple of 32;
  * the header is padded so the loop start byte is a multiple of 2048 (a disc sector);
  * loop start byte = data + loop start / 32 * 18 * channels;
  * loop end byte = data + ceil(loop end / 32) * 18 * channels;
  * the end frame's padding makes the file a multiple of 2048 bytes (at least 18 bytes of tail).

`encode` reads a 16-bit WAV, takes the loop from its `smpl` chunk (as media.py writes it and audio
editors keep it) unless told otherwise, and uses ffmpeg's ADX encoder for the frames (same
500 Hz coefficients); everything around the frames is written here.

Usage:
  python3 tools/assets/adx.py info   <file.adx>
  python3 tools/assets/adx.py check  <files or directories ...>   (exit 1 if any breaks the rules)
  python3 tools/assets/adx.py encode <in.wav> <out.adx> [--loop START END | --no-loop]
      START and END are inclusive sample numbers of the WAV, like the smpl chunk's.
"""
from __future__ import annotations

import argparse
import math
import shutil
import struct
import subprocess
import sys
from array import array
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import wav  # noqa: E402

COPYRIGHT = b"(c)CRI"
SECTOR = 2048


@dataclass
class Header:
    data_start: int
    channels: int
    rate: int
    samples: int
    version: int
    loop: tuple[int, int, int, int, int] | None   # alignment, start, start byte, end, end byte

    @property
    def frame_bytes(self) -> int:
        return 18 * self.channels


def parse(d: bytes) -> Header:
    if len(d) < 0x14 or d[0] != 0x80 or d[1] != 0:
        raise ValueError("not an ADX file")
    off = struct.unpack_from(">H", d, 2)[0]
    enc, block, bits, ch = d[4:8]
    rate, samples = struct.unpack_from(">II", d, 8)
    if (enc, block, bits) != (3, 18, 4):
        raise ValueError(f"unsupported ADX encoding {enc}/{block}/{bits}")
    loop = None
    if d[0x12] == 4 and off + 4 >= 0x38:
        align, _, enabled, start, start_b, end, end_b = struct.unpack_from(">HHIIIII", d, 0x20)
        if enabled:
            loop = (align, start, start_b, end, end_b)
    return Header(off + 4, ch, rate, samples, d[0x12], loop)


def problems(d: bytes) -> list[str]:
    """How a file departs from the layout every ADX on the disc follows (empty = none)."""
    try:
        h = parse(d)
    except ValueError as e:
        return [str(e)]
    out = []
    if struct.unpack_from(">H", d, 0x10)[0] != 500 or h.version not in (3, 4) or d[0x13] != 0:
        out.append("cut-off, version or flags differ from the game's (500, 3 or 4, 0)")
    if d[h.data_start - 6:h.data_start] != COPYRIGHT:
        out.append('"(c)CRI" does not end at the data offset')
    one_shot_start = {3: 0x24, 4: 0x28}.get(h.version)
    if h.loop is None and h.data_start != one_shot_start:
        out.append(f"one-shot data offset is 0x{h.data_start:X}, not 0x{one_shot_start or 0x28:X}")
    end = h.data_start + math.ceil(h.samples / 32) * h.frame_bytes
    tail = d[end:]
    if len(tail) < 4 or tail[:2] != b"\x80\x01" or struct.unpack_from(">H", tail, 2)[0] != len(tail) - 4 \
            or any(tail[4:]):
        out.append("the end frame is missing or malformed")
    if h.loop:
        align, start, start_b, end_s, end_b = h.loop
        fb = h.frame_bytes
        if start % 32 or start_b != h.data_start + start // 32 * fb or start_b % SECTOR:
            out.append("loop start is not frame- and sector-aligned as the game's are")
        if end_b != h.data_start + math.ceil(end_s / 32) * fb:
            out.append("loop end byte does not match the loop end sample")
        if not start < end_s <= h.samples:
            out.append("loop points are out of order or past the end")
        if len(d) % SECTOR:
            out.append("a looping file must be a multiple of 2048 bytes")
    elif len(tail) != 18:
        out.append("a one-shot file ends with an 18-byte end frame")
    return out


def ffmpeg_frames(samples: array, channels: int, rate: int) -> bytes:
    """ADX frames for interleaved 16-bit samples, from ffmpeg's encoder (header discarded)."""
    if not shutil.which("ffmpeg"):
        raise SystemExit("ffmpeg not found on PATH (it is also what media.py uses)")
    cmd = ["ffmpeg", "-nostdin", "-hide_banner", "-v", "error", "-f", "s16le", "-ar", str(rate),
           "-ac", str(channels), "-i", "-", "-c:a", "adpcm_adx", "-f", "adx", "-"]
    r = subprocess.run(cmd, input=samples.tobytes(), capture_output=True)
    if r.returncode != 0:
        raise SystemExit(f"ffmpeg failed: {r.stderr.decode(errors='replace').strip()[:300]}")
    out = r.stdout
    start = struct.unpack_from(">H", out, 2)[0] + 4
    n = math.ceil(len(samples) // channels / 32) * 18 * channels
    frames = out[start:start + n]
    if len(frames) != n:
        raise SystemExit("ffmpeg produced fewer ADX frames than expected")
    return frames


def build(samples: array, channels: int, rate: int, loop: tuple[int, int] | None) -> bytes:
    """An ADX file in the game's layout. `loop` is (first sample, last sample) inclusive."""
    if channels not in (1, 2):
        raise SystemExit("ADX here is mono or stereo")
    count = len(samples) // channels
    align = 0
    if loop:
        start, last = loop
        if not 0 <= start <= last < count:
            raise SystemExit(f"loop {start}-{last} is outside the {count} samples")
        align = (-start) % 32
        if align:
            samples = array("h", bytes(2 * channels * align)) + samples
            count += align
        loop = (start + align, last + 1 + align)       # stored end is exclusive
    frames = ffmpeg_frames(samples, channels, rate)
    fb = 18 * channels
    head = bytearray(0x14)
    head[0:2] = b"\x80\x00"
    head[4:8] = bytes((3, 18, 4, channels))
    struct.pack_into(">II", head, 8, rate, count)
    struct.pack_into(">HBB", head, 0x10, 500, 4, 0)
    if loop is None:
        data_start = 0x28
        tail = b"\x80\x01" + struct.pack(">H", 14) + bytes(14)
    else:
        start, end = loop
        before = start // 32 * fb
        data_start = 0x38 + len(COPYRIGHT)
        data_start += (-(data_start + before)) % SECTOR
        fields = struct.pack(">HHIIIII", align, 1, 1, start, data_start + before, end,
                             data_start + math.ceil(end / 32) * fb)
        head += bytes(0x20 - len(head)) + fields
        end_of_data = data_start + len(frames)
        pad = 18 + (-(end_of_data + 18)) % SECTOR
        tail = b"\x80\x01" + struct.pack(">H", pad - 4) + bytes(pad - 4)
    struct.pack_into(">H", head, 2, data_start - 4)
    head += bytes(data_start - len(COPYRIGHT) - len(head)) + COPYRIGHT
    return bytes(head) + frames + tail


def cmd_info(args) -> None:
    d = Path(args.file).read_bytes()
    h = parse(d)
    print(f"{args.file}: {h.channels} ch, {h.rate} Hz, {h.samples:,} samples "
          f"({h.samples / h.rate:.2f} s), version {h.version}, data at 0x{h.data_start:X}")
    if h.loop:
        align, start, start_b, end, end_b = h.loop
        print(f"  loop {start:,}-{end:,} (end exclusive), bytes 0x{start_b:X}-0x{end_b:X}, "
              f"{align} alignment samples")
    for p in problems(d):
        print(f"  differs from the game's layout: {p}")


def cmd_check(args) -> None:
    files = []
    for s in args.paths:
        p = Path(s)
        files += sorted(p.rglob("*.adx")) if p.is_dir() else [p]
    bad = 0
    for f in files:
        pr = problems(f.read_bytes())
        if pr:
            bad += 1
            print(f"{f}: " + "; ".join(pr))
    print(f"{len(files) - bad}/{len(files)} files follow the game's ADX layout")
    if bad:
        sys.exit(1)


def cmd_encode(args) -> None:
    w = wav.read(Path(args.wav))
    loop = None if args.no_loop else (tuple(args.loop) if args.loop else w.loop)
    out = build(w.samples, w.channels, w.rate, loop)
    pr = problems(out)
    if pr:
        raise SystemExit("internal error, output breaks the layout: " + "; ".join(pr))
    Path(args.out).write_bytes(out)
    h = parse(out)
    what = f"loop {h.loop[1]:,}-{h.loop[3]:,}" if h.loop else "no loop"
    print(f"{args.out}: {len(out):,} bytes, {h.channels} ch, {h.rate} Hz, {h.samples:,} samples, {what}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("info"); s.add_argument("file"); s.set_defaults(fn=cmd_info)
    s = sub.add_parser("check"); s.add_argument("paths", nargs="+"); s.set_defaults(fn=cmd_check)
    s = sub.add_parser("encode"); s.add_argument("wav"); s.add_argument("out")
    g = s.add_mutually_exclusive_group()
    g.add_argument("--loop", nargs=2, type=int, metavar=("START", "END"))
    g.add_argument("--no-loop", action="store_true")
    s.set_defaults(fn=cmd_encode)
    args = ap.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
