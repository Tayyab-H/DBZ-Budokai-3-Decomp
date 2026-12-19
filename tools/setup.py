#!/usr/bin/env python3
"""Copy the game's executable from your own disc image into orig/.

  python3 tools/setup.py "DragonBall Z - Budokai 3 (USA).iso"
  python3 tools/setup.py path/to/SLUS_209.98        (an executable you already extracted)

Only the USA release (SLUS-20998) is supported: the file is checked against the expected
SHA-256 and refused otherwise. Nothing is downloaded and nothing leaves your machine.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from iso import Image  # noqa: E402

EXECUTABLE = "SLUS_209.98"


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("source", type=Path, help="your disc image (.iso) or SLUS_209.98")
    args = ap.parse_args()
    expected = json.loads((ROOT / "config/build.json").read_text(encoding="utf-8"))["target"]["sha256"]

    with args.source.open("rb") as f:
        head = f.read(4)
        if head == b"\x7fELF":
            f.seek(0)
            data = f.read()
        else:
            files = Image(f).iso_files()
            entry = files.get(EXECUTABLE)
            if entry is None:
                raise SystemExit(f"{args.source} has no {EXECUTABLE}: is it the USA release?")
            f.seek(entry["lba"] * 2048)
            data = f.read(entry["size"])
    digest = hashlib.sha256(data).hexdigest()
    if digest != expected:
        raise SystemExit(f"{EXECUTABLE} from {args.source} is not the USA retail executable "
                         f"(SHA-256 {digest}, expected {expected})")
    out = ROOT / "orig" / EXECUTABLE
    out.parent.mkdir(exist_ok=True)
    out.write_bytes(data)
    print(f"wrote {out.relative_to(ROOT)} ({len(data):,} bytes, verified)")


if __name__ == "__main__":
    main()
