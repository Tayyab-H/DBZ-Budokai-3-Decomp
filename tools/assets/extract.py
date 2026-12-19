"""Extract the game's data from your own disc into assets/, ready for modding.

Give it the disc image (an .iso of SLUS_209.98), or a directory holding the disc's files:

  0. ISO only: every file and the disc layout -> assets/disc/ (tools/iso.py); this is what lets
     tools/assets/build.py rebuild the image
  1. every AFS archive -> assets/<ARCHIVE>/<index>.<ext> + afs.json        (tools/assets/afs.py)
  2. every AMB bundle  -> assets/<ARCHIVE>/<index>.d/ (nested, original names
                          where the bundle has them) + amb.json            (tools/assets/amb.py)
  3. ADX audio and Sofdec video -> assets/converted/ as WAV and MP4        (tools/assets/media.py)

The archives are not kept twice: assets/<ARCHIVE>/ is their editable form, and build.py packs
them again. Rebuild with tools/assets/build.py.

Usage: python3 tools/assets/extract.py <image.iso | disc_dir> [--no-bundles] [--no-convert]
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import afs  # noqa: E402
import amb  # noqa: E402
import iso  # noqa: E402
import media  # noqa: E402

ASSETS = afs.ROOT / "assets"


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("disc", help="disc image (.iso) or a directory holding the disc's files")
    p.add_argument("--no-bundles", action="store_true", help="leave AMB bundles packed")
    p.add_argument("--no-convert", action="store_true", help="skip WAV/MP4 conversion")
    args = p.parse_args()
    src = Path(args.disc)
    from_image = src.is_file()
    if from_image:
        layout = iso.extract(src, ASSETS / "disc")
        print(f"{src.name}: {len(layout['files'])} files and the disc layout -> {ASSETS / 'disc'}")
        src = ASSETS / "disc"
    found = [f for f in src.rglob("*") if f.is_file()]
    archives = sorted(f for f in found if f.suffix.upper() == ".AFS")
    movies = sorted(f for f in found if f.suffix.upper() == ".SFD")
    if not archives:
        raise SystemExit(f"no .AFS archives in {src}")
    for arc in archives:
        out = ASSETS / arc.stem.upper()
        files = afs.extract(arc, out)
        bundles = inner = 0
        if not args.no_bundles:
            for name in files:
                if name and name.endswith(".amb"):
                    inner += amb.extract((out / name).read_bytes(), out / (name[:-4] + ".d"))
                    bundles += 1
        print(f"{arc.name}: {sum(1 for x in files if x)} files, {bundles} bundles unpacked "
              f"({inner} files inside) -> {out}")
        if from_image:
            arc.unlink()  # assets/<ARCHIVE>/ is the editable copy; build.py packs it again
    if not args.no_convert:
        sys.argv = [sys.argv[0], *(str(ASSETS / a.stem.upper()) for a in archives), *map(str, movies)]
        media.main()


if __name__ == "__main__":
    main()
