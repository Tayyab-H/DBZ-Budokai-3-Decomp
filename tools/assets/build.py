"""Rebuild the game's archives and disc image from assets/ (the output of tools/assets/extract.py).

  1. every assets/<ARCHIVE>/ -> build/disc/USR/<ARCHIVE>.AFS (unpacked bundles <index>.d/ are
     packed back first, so edits anywhere in the tree are picked up);
  2. the executable: --elf, else build/SLUS_209.98 (the executable built from source by
     tools/build.py), else the disc's own copy;
  3. if the disc was extracted from an ISO: the disc image, build/<image name>, with every other
     file taken from assets/disc/ (tools/iso.py).

Each output is reported as "identical to the original" or "modified". An unmodified tree, with
the executable built from source, rebuilds the original disc image byte for byte.

Usage: python3 tools/assets/build.py [--elf <SLUS_209.98>] [--no-iso]
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import afs  # noqa: E402
import iso  # noqa: E402

ROOT = afs.ROOT
ASSETS = ROOT / "assets"
BUILD = ROOT / "build"


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--elf", help="executable to put on the disc")
    p.add_argument("--no-iso", action="store_true", help="only rebuild the archives")
    args = p.parse_args()
    disc = ASSETS / "disc"
    layout = json.loads((disc / "iso.json").read_text(encoding="utf-8")) if (disc / "iso.json").exists() else None
    disc_paths = {Path(f["path"]).name.upper(): f["path"] for f in layout["files"]} if layout else {}

    overrides: dict[str, Path] = {}
    dirs = sorted(d for d in ASSETS.glob("*") if (d / "afs.json").exists())
    if not dirs:
        raise SystemExit("nothing to build: run tools/assets/extract.py first")
    for d in dirs:
        name = json.loads((d / "afs.json").read_text(encoding="utf-8"))["archive"]
        disc_path = disc_paths.get(name.upper(), f"USR/{name}")
        out = BUILD / "disc" / disc_path
        same = afs.pack(d, out)
        overrides[disc_path] = out
        print(f"{disc_path}: {out.stat().st_size:,} bytes, {'identical to the original' if same else 'modified'}")
    if not layout or args.no_iso:
        return

    exe = next(f["path"] for f in layout["files"] if f["path"].upper().startswith("SLUS_"))
    if args.elf:
        overrides[exe] = Path(args.elf)
    elif (BUILD / exe).exists():
        overrides[exe] = BUILD / exe
    origin = f"from {overrides[exe]}" if exe in overrides else "the disc's own copy (no build/SLUS_209.98)"
    print(f"{exe}: {origin}")
    out = BUILD / layout["image"]
    same, digest = iso.build(disc, out, overrides)
    print(f"{out.name}: sha256 {digest[:16]}, {'identical to the original' if same else 'modified'} -> {out}")


if __name__ == "__main__":
    main()
