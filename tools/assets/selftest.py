"""Self-test for the disc tools: run after changing tools/iso.py or tools/assets/.

Needs a completed tools/assets/extract.py run (assets/) from the disc image. Checks:

  1. every AMB bundle under assets/ rebuilds byte-identically from its parsed form;
  2. the unmodified disc rebuilds byte-identically (archives packed from assets/);
  3. a modded disc: an AMB entry grown by ~320 KB (its archive grows), the executable grown by
     1 MiB (everything after it in its run moves), DUMMY.DAT halved. The image is re-read
     independently (tools/iso.py check logic): ISO9660 and UDF must agree, every UDF tag and CRC
     must be valid, no file may overlap, every file must read back byte-identical to its
     source, the image size must not change, and no metadata other than the moved files'
     records and entries may change.

Temporary images go to a scratch directory (default build/selftest/, about 5 GB) and are deleted.

Usage: python3 tools/assets/selftest.py [--scratch DIR] [--keep]
"""
from __future__ import annotations

import argparse
import json
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import afs  # noqa: E402
import amb  # noqa: E402
import iso  # noqa: E402

ROOT = afs.ROOT
ASSETS = ROOT / "assets"
DISC = ASSETS / "disc"
failures: list[str] = []


def check(ok: bool, what: str) -> None:
    print(f"  {'ok  ' if ok else 'FAIL'} {what}")
    if not ok:
        failures.append(what)


def pack_archives(scratch: Path) -> dict[str, Path]:
    layout = json.loads((DISC / "iso.json").read_text(encoding="utf-8"))
    paths = {Path(f["path"]).name.upper(): f["path"] for f in layout["files"]}
    out = {}
    for d in sorted(x for x in ASSETS.glob("*") if (x / "afs.json").exists()):
        name = json.loads((d / "afs.json").read_text(encoding="utf-8"))["archive"]
        dst = scratch / name
        check(afs.pack(d, dst), f"{name} packs byte-identically from assets/{d.name}/")
        out[paths[name.upper()]] = dst
    return out


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--scratch", default=str(ROOT / "build" / "selftest"))
    p.add_argument("--keep", action="store_true", help="keep the scratch images")
    args = p.parse_args()
    if not (DISC / "iso.json").exists():
        raise SystemExit("run tools/assets/extract.py <image.iso> first")
    scratch = Path(args.scratch)
    scratch.mkdir(parents=True, exist_ok=True)
    try:
        print("1. AMB bundles")
        bundles = [b for b in ASSETS.glob("*/*.amb")]
        bad = [b for b in bundles if amb.rebuild(b.read_bytes()) != b.read_bytes()]
        check(not bad and bool(bundles), f"{len(bundles) - len(bad)}/{len(bundles)} bundles rebuild byte-identically")

        print("2. unmodified disc")
        archives = pack_archives(scratch)
        same, _ = iso.build(DISC, scratch / "unmodified.iso", archives)
        check(same, "disc image rebuilds byte-identically")
        (scratch / "unmodified.iso").unlink()

        print("3. modded disc")
        layout = json.loads((DISC / "iso.json").read_text(encoding="utf-8"))
        data_usa = next(k for k in archives if k.upper().endswith("DATA_USA.AFS"))
        with archives[data_usa].open("rb") as f:
            toc = afs.read_toc(f)
            datas = list(afs.entries_from_archive(f, toc))
        k = next(i for i, d in enumerate(datas) if d[:4] == amb.MAGIC)
        entries = amb.parse(datas[k])
        j = next(i for i, e in enumerate(entries) if e.data is not None)
        entries[j].data += b"MODTEST!" * 40013
        datas[k] = amb.build(entries, amb.has_names(datas[k]))
        modded_afs = scratch / "modded_DATA_USA.AFS"
        with modded_afs.open("wb") as w:
            for c in afs.build([len(d) for d in datas], iter(datas)):
                w.write(c)
        exe = next(f["path"] for f in layout["files"] if f["path"].upper().startswith("SLUS_"))
        modded_exe = scratch / "modded_exe"
        modded_exe.write_bytes((DISC / exe).read_bytes() + b"\x5a" * ((1 << 20) + 5))
        modded_dummy = scratch / "modded_DUMMY.DAT"
        dummy = (DISC / "DUMMY.DAT").read_bytes()
        modded_dummy.write_bytes(dummy[:len(dummy) // 2 + 7])
        over = {**archives, data_usa: modded_afs, exe: modded_exe, "DUMMY.DAT": modded_dummy}
        image = scratch / "modded.iso"
        iso.build(DISC, image, over)
        orig = {f["path"]: f for f in layout["files"]}
        with image.open("rb") as f:
            img = iso.Image(f)
            try:
                files = iso.files_of(img)
                check(True, "ISO9660 and UDF agree; UDF tags/CRCs valid; no overlaps")
            except SystemExit as e:
                check(False, f"file systems consistent ({e})")
                return
            moved = sum(fe["lba"] != orig[fe["path"]]["lba"] for fe in files)
            check(moved > 0, f"{moved} files relocated")
            wrong = []
            for fe in files:
                src = over.get(fe["path"], DISC / fe["path"])
                f.seek(fe["lba"] * iso.S)
                if f.read(fe["size"]) != src.read_bytes():
                    wrong.append(fe["path"])
            check(not wrong, f"all {len(files)} files read back byte-identical {wrong or ''}")
            f.seek(0, 2)
            check(f.tell() == layout["sectors"] * iso.S, "image size unchanged")
            patched = {x["record"][0] for x in layout["files"]} | {x["entry"] for x in layout["files"]}
            changed = []
            with (DISC / "iso_meta.bin").open("rb") as m:
                for start, count in layout["meta"]:
                    for n in range(start, start + count):
                        if img.read(n) != m.read(iso.S) and n not in patched:
                            changed.append(n)
            check(not changed, f"no other metadata changed {changed or ''}")
    finally:
        if not args.keep:
            shutil.rmtree(scratch, ignore_errors=True)
    print("PASSED" if not failures else f"FAILED: {len(failures)} check(s)")
    if failures:
        sys.exit(1)


if __name__ == "__main__":
    main()
