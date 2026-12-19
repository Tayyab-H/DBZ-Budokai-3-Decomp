"""Extract and rebuild the game's sound banks (Sony .hd header + .bd body).

Sound effects and instrument samples live in Sony SDK sound banks: a header (`.hd`) of chunks
whose tags are stored reversed ("IECSsreV" = SCEIVers, then SCEIHead, SCEIVagi, ...) and a body
(`.bd`) of PS2 SPU ADPCM samples, stored in the bundle entry just before its header. The game
has 66 banks (3,611 samples). The other 66 files that start with SCEIVers are sound sequences
(SCEISequ); they carry no samples and amb.py names them `.sq`.

What matters for editing is the SCEIVagi chunk: per sample, its offset in the body, its sample
rate and a loop flag. Everything else in the header (programs, splits, envelopes) refers to
samples by number, so a sample can change length and the bank stays valid; only the offsets and
the body size in SCEIHead change.

How the game's samples are laid out (all 3,611 follow it, and `pack` writes the same):
  * each sample starts with one silent 16-byte frame;
  * a one-shot ends with a frame flagged 1 (end) and then a silent frame flagged 7;
  * a looping sample flags its frames 2, the loop's first frame 6 and its last frame 3; loop
    points therefore sit on frame boundaries (28 samples).

`extract` writes, per sample, a WAV (16-bit mono at the sample's rate; loops in a `smpl` chunk;
the silent lead-in and tail frames left out) and the exact ADPCM as a standard `.vag` file (a
"VAGp" header, which other PS2 audio tools read), plus bank.json. `pack` rebuilds the bank: a
sample whose WAV was edited is encoded again (its rate and loop taken from the WAV), one whose
.vag was replaced is taken as is, the rest are copied, so an unedited bank rebuilds
byte-identically. Loop points that are not on 28-sample boundaries are moved onto them: silence
is added before the start, and the end moves back to the last whole frame.

Usage:
  python3 tools/assets/soundbank.py list    <bank.hd>
  python3 tools/assets/soundbank.py extract [<bank.hd> ...]  (default: every bank in assets/)
        -> assets/converted/<ARCHIVE>/<path>/<name>.bank/
  python3 tools/assets/soundbank.py pack    <dir.bank> [--out DIR]
        (default: writes the .hd/.bd back where they were extracted from)
  python3 tools/assets/soundbank.py verify  [<files or directories> ...]   (default: assets/)
"""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from array import array
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import wav  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
ASSETS = ROOT / "assets"
OUT = ASSETS / "converted"
FRAME = 16
PER_FRAME = 28
FILTERS = ((0, 0), (60, 0), (115, -52), (98, -55), (122, -60))
END, REPEAT, START = 1, 2, 4


def chunk_tag(d: bytes, off: int) -> str | None:
    if off < 0 or off + 8 > len(d) or d[off:off + 4] != b"IECS":
        return None
    return d[off + 4:off + 8][::-1].decode("latin-1")


def is_bank(d: bytes) -> bool:
    return chunk_tag(d, 0) == "Vers" and chunk_tag(d, 0x10) == "Head"


def is_sequence(d: bytes) -> bool:
    return chunk_tag(d, 0) == "Vers" and chunk_tag(d, 0x10) == "Sequ"


@dataclass
class Bank:
    hd: bytes
    vagi: int                       # offset of the SCEIVagi chunk
    entries: list[tuple[int, int, int]]   # per sample number: (body offset, rate, loop flag)
    blobs: list[bytes]              # the body cut at every distinct sample offset, in body order
    starts: list[int]               # body offset of each blob

    def blob_of(self, entry: int) -> int:
        return self.starts.index(self.entries[entry][0])


def parse(hd: bytes, bd: bytes) -> Bank:
    if not is_bank(hd):
        raise ValueError("not a sound bank header (SCEIVers + SCEIHead)")
    head = 0x10
    if struct.unpack_from("<I", hd, head + 0x10)[0] != len(bd):
        raise ValueError(f"body is {len(bd)} bytes; the header expects "
                         f"{struct.unpack_from('<I', hd, head + 0x10)[0]}")
    vagi = next((o for o in struct.unpack_from("<10i", hd, head + 0x14) if chunk_tag(hd, o) == "Vagi"), None)
    if vagi is None:
        raise ValueError("no SCEIVagi chunk")
    n = struct.unpack_from("<I", hd, vagi + 0xC)[0] + 1
    entries = []
    for i in range(n):
        o = vagi + struct.unpack_from("<I", hd, vagi + 0x10 + 4 * i)[0]
        off, rate, loop, _ = struct.unpack_from("<IHBB", hd, o)
        entries.append((off, rate, loop))
    starts = sorted({e[0] for e in entries})
    if starts and starts[0] != 0:
        raise ValueError("the body does not start with a sample")
    bounds = starts + [len(bd)]
    blobs = [bd[bounds[i]:bounds[i + 1]] for i in range(len(starts))]
    return Bank(hd, vagi, entries, blobs, starts)


def build(bank: Bank, blobs: list[bytes], rates: dict[int, int] | None = None,
          loops: dict[int, int] | None = None) -> tuple[bytes, bytes]:
    """Header and body with `blobs` in place of the bank's (same order). `rates`/`loops` give new
    values per sample number."""
    hd = bytearray(bank.hd)
    new_starts, o = [], 0
    for b in blobs:
        new_starts.append(o)
        o += len(b)
    struct.pack_into("<I", hd, 0x20, o)
    for i, (off, rate, loop) in enumerate(bank.entries):
        at = bank.vagi + struct.unpack_from("<I", hd, bank.vagi + 0x10 + 4 * i)[0]
        rate = (rates or {}).get(i, rate)
        loop = (loops or {}).get(i, loop)
        struct.pack_into("<IHB", hd, at, new_starts[bank.starts.index(off)], rate, loop)
    return bytes(hd), b"".join(blobs)


# ------------------------------------------------------------------ SPU ADPCM
# The arithmetic is the SPU's (as PCSX2 and the psx-spx notes give it): prediction rounded with
# +32 before the shift, every sample clamped to 16 bits and kept as history. ffmpeg's PSX decoder
# truncates instead and keeps unclamped history, so its output drifts from this by a few units.
def decode(blob: bytes) -> tuple[array, tuple[int, int] | None]:
    """Samples of one sample (lead-in frame and silent tail left out) and its loop, inclusive,
    in those samples' numbering."""
    out = array("h")
    h1 = h2 = 0
    loop_start = loop_end = None
    frames = [blob[i:i + FRAME] for i in range(0, len(blob) - FRAME + 1, FRAME)]
    for k, fr in enumerate(frames):
        flags = fr[1]
        if k == 0 and fr == bytes(FRAME):
            continue                       # the silent lead-in
        if flags == (END | REPEAT | START) and not any(fr[2:]):
            break                          # the silent tail after a one-shot
        if flags & START:
            loop_start = len(out)
        shift, f = fr[0] & 0xF, min(fr[0] >> 4, 4)
        c0, c1 = FILTERS[f]
        for byte in fr[2:]:
            for nib in (byte & 0xF, byte >> 4):
                s = ((nib - 16 if nib & 8 else nib) << 12) >> shift
                s += (h1 * c0 + h2 * c1 + 32) >> 6
                s = -32768 if s < -32768 else 32767 if s > 32767 else s
                h2, h1 = h1, s
                out.append(s)
        if flags & END:
            if flags & REPEAT:
                loop_end = len(out) - 1
            break
    loop = (loop_start, loop_end) if loop_start is not None and loop_end is not None else None
    return out, loop


def encode_frame(block: list[int], h1: int, h2: int) -> tuple[bytes, int, int]:
    """One frame (flags byte left 0) for 28 samples: the filter and shift with the least error."""
    best = None
    for f, (c0, c1) in enumerate(FILTERS):
        # shift from the largest residual predicted from the original samples
        p1, p2, peak = h1, h2, 0
        for x in block:
            r = x - ((p1 * c0 + p2 * c1 + 32) >> 6)
            peak = max(peak, abs(r))
            p2, p1 = p1, x
        shift = 12
        while shift > 0 and peak > (7 << (12 - shift)):
            shift -= 1
        q1, q2, err, nibs = h1, h2, 0, []
        step = 1 << (12 - shift)
        for x in block:
            pred = (q1 * c0 + q2 * c1 + 32) >> 6
            n = round((x - pred) / step)
            n = -8 if n < -8 else 7 if n > 7 else n
            s = ((n << 12) >> shift) + pred
            s = -32768 if s < -32768 else 32767 if s > 32767 else s
            err += (x - s) * (x - s)
            q2, q1 = q1, s
            nibs.append(n & 0xF)
        if best is None or err < best[0]:
            best = (err, f, shift, nibs, q1, q2)
    _, f, shift, nibs, q1, q2 = best
    data = bytes((f << 4 | shift, 0)) + bytes(nibs[i] | nibs[i + 1] << 4 for i in range(0, PER_FRAME, 2))
    return data, q1, q2


def encode(samples: array, loop: tuple[int, int] | None) -> tuple[bytes, bool]:
    """A sample laid out like the game's (see the module notes). Returns (blob, looped)."""
    pcm = list(samples)
    if loop:
        start, last = loop
        pad = (-start) % PER_FRAME
        pcm = [0] * pad + pcm[:last + 1]
        start += pad
        end = len(pcm) // PER_FRAME * PER_FRAME        # the loop ends on a whole frame
        if end <= start:
            raise ValueError("the loop is shorter than one 28-sample frame")
        pcm = pcm[:end]
    else:
        pcm += [0] * ((-len(pcm)) % PER_FRAME)
    if not pcm:
        pcm = [0] * PER_FRAME
    frames, h1, h2 = [], 0, 0
    for i in range(0, len(pcm), PER_FRAME):
        fr, h1, h2 = encode_frame(pcm[i:i + PER_FRAME], h1, h2)
        frames.append(bytearray(fr))
    if loop:
        first = start // PER_FRAME
        for k, fr in enumerate(frames):
            fr[1] = REPEAT | (START if k == first else 0)
        frames[-1][1] |= END
    else:
        frames[-1][1] = END
        frames.append(bytearray((0, END | REPEAT | START)) + bytes(14))
    return bytes(FRAME) + b"".join(frames), bool(loop)


# ------------------------------------------------------------------ VAG files
def vag_file(blob: bytes, rate: int, name: str) -> bytes:
    head = b"VAGp" + struct.pack(">III", 0x20, 0, len(blob)) + struct.pack(">I", rate) + bytes(12)
    return head + name.encode("ascii", "replace")[:15].ljust(16, b"\0") + blob


def read_vag(d: bytes) -> tuple[bytes, int]:
    if d[:4] != b"VAGp":
        raise ValueError("not a VAGp file")
    size, rate = struct.unpack_from(">II", d, 12)
    return d[0x30:0x30 + size], rate


# ------------------------------------------------------------------ files
def body_for(hd_path: Path) -> Path:
    """The .bd stored in the bundle entry just before the header."""
    entries = sorted(p for p in hd_path.parent.iterdir() if p.is_file() and p.suffix != ".json")
    i = entries.index(hd_path)
    if i == 0 or entries[i - 1].suffix.lower() != ".bd":
        raise ValueError(f"{hd_path}: no .bd entry just before it")
    return entries[i - 1]


def banks_in(paths: list[Path]):
    for p in paths:
        for f in (sorted(p.rglob("*.hd")) if p.is_dir() else [p]):
            if OUT in f.parents:
                continue
            if is_bank(f.read_bytes()[:0x20]):
                yield f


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


def extract(hd_path: Path, out: Path | None = None) -> Path:
    bd_path = body_for(hd_path)
    bank = parse(hd_path.read_bytes(), bd_path.read_bytes())
    if out is None:
        r = Path(rel(hd_path))
        out = OUT / r.parent / (r.stem + ".bank") if not r.is_absolute() else hd_path.with_suffix(".bank")
    out.mkdir(parents=True, exist_ok=True)
    width = max(2, len(str(len(bank.blobs) - 1)))
    rows = []
    for j, blob in enumerate(bank.blobs):
        users = [i for i, e in enumerate(bank.entries) if e[0] == bank.starts[j]]
        rate = bank.entries[users[0]][1]
        samples, loop = decode(blob)
        name = f"{j:0{width}}"
        w = wav.Wav(rate, 1, samples, loop)
        wav.write(out / f"{name}.wav", w)
        vag = vag_file(blob, rate, name)
        (out / f"{name}.vag").write_bytes(vag)
        rows.append({"sample_numbers": users, "wav": f"{name}.wav", "vag": f"{name}.vag", "rate": rate,
                     "loop": bool(loop), "wav_sha1": sha1((out / f"{name}.wav").read_bytes()),
                     "vag_sha1": sha1(vag)})
    manifest = {"format": "Sony sound bank (SCEIVers/SCEIHead/SCEIVagi)", "hd": rel(hd_path),
                "bd": rel(bd_path), "samples": rows}
    (out / "bank.json").write_text(json.dumps(manifest, indent=1) + "\n", encoding="utf-8")
    return out


def pack(src: Path) -> tuple[bytes, bytes, list[str], Path, Path]:
    m = json.loads((src / "bank.json").read_text(encoding="utf-8"))
    hd_path, bd_path = from_rel(m["hd"]), from_rel(m["bd"])
    bank = parse(hd_path.read_bytes(), bd_path.read_bytes())
    if len(bank.blobs) != len(m["samples"]):
        raise SystemExit(f"{src}: bank.json lists {len(m['samples'])} samples, the bank has {len(bank.blobs)}")
    blobs, rates, loops, changed = [], {}, {}, []
    for j, row in enumerate(m["samples"]):
        w_path, v_path = src / row["wav"], src / row["vag"]
        blob = bank.blobs[j]
        if w_path.exists() and sha1(w_path.read_bytes()) != row["wav_sha1"]:
            w = wav.read(w_path)
            if w.channels != 1:
                raise SystemExit(f"{w_path}: sound bank samples are mono")
            blob, looped = encode(w.samples, w.loop)
            for i in row["sample_numbers"]:
                rates[i], loops[i] = w.rate, int(looped)
            changed.append(f"{row['wav']} (encoded from WAV)")
        elif v_path.exists() and sha1(v_path.read_bytes()) != row["vag_sha1"]:
            blob, rate = read_vag(v_path.read_bytes())
            for i in row["sample_numbers"]:
                rates[i] = rate
            changed.append(f"{row['vag']} (taken from .vag)")
        blobs.append(blob)
    hd2, bd2 = build(bank, blobs, rates, loops)
    return hd2, bd2, changed, hd_path, bd_path


def cmd_list(args) -> None:
    hd_path = Path(args.file)
    bank = parse(hd_path.read_bytes(), body_for(hd_path).read_bytes())
    print(f"{hd_path}: {len(bank.entries)} samples, body {sum(map(len, bank.blobs)):,} bytes")
    for i, (off, rate, loop) in enumerate(bank.entries):
        blob = bank.blobs[bank.blob_of(i)]
        n = len(decode(blob)[0])
        print(f"  {i:3}  body 0x{off:06X}  {len(blob):7,} B  {rate:5} Hz  {n / rate:6.2f} s  {'loop' if loop else ''}")


def cmd_extract(args) -> None:
    paths = [Path(p) for p in args.files] or [ASSETS]
    n = 0
    for hd in banks_in(paths):
        out = extract(hd)
        n += 1
        if args.files:
            print(f"{hd} -> {out}")
    print(f"{n} sound bank(s) extracted")


def cmd_pack(args) -> None:
    src = Path(args.dir)
    hd2, bd2, changed, hd_path, bd_path = pack(src)
    same = hd_path.read_bytes() == hd2 and bd_path.read_bytes() == bd2
    if args.out:
        out = Path(args.out)
        out.mkdir(parents=True, exist_ok=True)
        hd_path, bd_path = out / hd_path.name, out / bd_path.name
    hd_path.write_bytes(hd2)
    bd_path.write_bytes(bd2)
    print(f"{hd_path.name} + {bd_path.name}: {'identical to the bank it came from' if same else 'modified'}"
          + (": " + ", ".join(changed) if changed else ""))


def cmd_verify(args) -> None:
    paths = [Path(p) for p in args.paths] or [ASSETS]
    ok = bad = samples = 0
    for hd_path in banks_in(paths):
        try:
            hd, bd = hd_path.read_bytes(), body_for(hd_path).read_bytes()
            bank = parse(hd, bd)
            same = build(bank, bank.blobs) == (hd, bd)
            for blob in bank.blobs:
                s, loop = decode(blob)
                if not s:
                    raise ValueError("a sample decodes to nothing")
                samples += 1
        except ValueError as e:
            same = False
            print(f"{hd_path}: {e}")
        if same:
            ok += 1
        else:
            bad += 1
            print(f"{hd_path}: DOES NOT rebuild identically")
    print(f"{ok}/{ok + bad} banks rebuild byte-identically; {samples} samples decode")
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
