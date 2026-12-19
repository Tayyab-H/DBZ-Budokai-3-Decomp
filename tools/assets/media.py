"""Convert the game's standard media to everyday formats with ffmpeg.

  * CRI ADX audio (.adx)   -> 16-bit WAV. Looping tracks (the music) keep their loop points in
                              the WAV's standard `smpl` chunk, which audio editors and samplers read.
  * CRI Sofdec video (.sfd) -> MP4 (H.264 + AAC), displayed at 4:3 like on the console.

ffmpeg must be on PATH (it decodes ADX and Sofdec natively). Conversion is one-way: the game
cannot play WAV or MP4, so modded audio or video must be re-encoded to ADX/Sofdec.

Usage:
  python3 tools/assets/media.py [paths ...]   (files or directories; default assets/)
Output goes to assets/converted/<archive>/<name>.wav|.mp4; up-to-date outputs are skipped.
"""
from __future__ import annotations

import argparse
import os
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ASSETS = ROOT / "assets"
OUT = ASSETS / "converted"


def adx_loop(head: bytes) -> tuple[int, int] | None:
    """(first sample, end sample exclusive) of an ADX file's loop, or None if it does not loop.
    The loop fields follow the version byte at 0x12 and exist only if the header is long enough."""
    data_start = struct.unpack_from(">H", head, 2)[0] + 4
    version = head[0x12]
    if version == 3 and data_start >= 0x2C:
        enabled, start, end = struct.unpack_from(">I", head, 0x18)[0], *struct.unpack_from(">I4xI", head, 0x1C)
    elif version == 4 and data_start >= 0x38:
        enabled, start, end = struct.unpack_from(">I", head, 0x24)[0], *struct.unpack_from(">I4xI", head, 0x28)
    else:
        return None
    return (start, end) if enabled else None


def add_smpl_chunk(wav: Path, rate: int, loop: tuple[int, int]) -> None:
    """Append a RIFF `smpl` chunk with one forward loop (end inclusive, as the format defines)."""
    data = bytearray(wav.read_bytes())
    start, end = loop
    smpl = struct.pack("<9I", 0, 0, round(1e9 / rate), 60, 0, 0, 0, 1, 0)
    smpl += struct.pack("<6I", 0, 0, start, end - 1, 0, 0)
    data += b"smpl" + struct.pack("<I", len(smpl)) + smpl
    struct.pack_into("<I", data, 4, len(data) - 8)
    wav.write_bytes(bytes(data))


def convert(src: Path) -> str:
    rel = src.relative_to(ASSETS) if src.is_relative_to(ASSETS) else Path(src.name)
    ext = ".wav" if src.suffix.lower() == ".adx" else ".mp4"
    dst = OUT / rel.with_suffix(ext)
    if dst.exists() and dst.stat().st_mtime >= src.stat().st_mtime:
        return "skipped"
    dst.parent.mkdir(parents=True, exist_ok=True)
    tmp = dst.with_name(dst.stem + ".tmp" + ext)
    base = ["ffmpeg", "-nostdin", "-hide_banner", "-v", "error", "-y", "-i", str(src),
            "-map_metadata", "-1", "-fflags", "+bitexact"]
    if ext == ".wav":
        cmd = base + ["-c:a", "pcm_s16le", "-flags", "+bitexact", str(tmp)]
    else:
        cmd = base + ["-c:v", "libx264", "-crf", "18", "-pix_fmt", "yuv420p", "-aspect", "4:3",
                      "-c:a", "aac", "-b:a", "192k", str(tmp)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        tmp.unlink(missing_ok=True)
        return f"FAILED {src}: {r.stderr.strip()[:200]}"
    if ext == ".wav":
        head = src.read_bytes()[:0x40]
        loop = adx_loop(head)
        if loop:
            add_smpl_chunk(tmp, struct.unpack_from(">I", head, 8)[0], loop)
    tmp.replace(dst)
    return "looped" if ext == ".wav" and loop else "converted"


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("paths", nargs="*", default=[str(ASSETS)])
    p.add_argument("-j", "--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    args = p.parse_args()
    if not shutil.which("ffmpeg"):
        raise SystemExit("ffmpeg not found on PATH")
    files = []
    for s in args.paths:
        path = Path(s).resolve()
        if path.is_dir():
            files += [f for f in sorted(path.rglob("*")) if f.suffix.lower() in (".adx", ".sfd")
                      and not f.is_relative_to(OUT)]
        else:
            files.append(path)
    counts: dict[str, int] = {}
    with ThreadPoolExecutor(args.jobs) as pool:
        for res in pool.map(convert, files):
            if res.startswith("FAILED"):
                print(res, file=sys.stderr)
                res = "failed"
            counts[res] = counts.get(res, 0) + 1
    print(f"{len(files)} files: " + ", ".join(f"{n} {k}" for k, n in sorted(counts.items())) + f" -> {OUT}")


if __name__ == "__main__":
    main()
