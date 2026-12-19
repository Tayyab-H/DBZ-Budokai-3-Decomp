# Game data (assets)

Tools in `tools/assets/` turn the data on your own copy of the game (USA, SLUS_209.98) into
files you can open and edit, and build a new disc image from them. No game data is in this
repository; everything is extracted locally into `assets/` (ignored by git).

## Quick start

Requirements: Python 3.10 or newer (on Windows, Linux or macOS) and, for audio and video conversion, [ffmpeg](https://ffmpeg.org)
on PATH. About 6 GB of free space.

1. Extract everything from your disc image (about 2 minutes):

   ```
   python3 tools/assets/extract.py "DragonBall Z - Budokai 3 (USA).iso"
   ```

   This writes:
   - `assets/ADX_USA/`, `assets/DATA_CMN/`, `assets/DATA_USA/`: one file per archive entry,
     with bundles unpacked into `<index>.d/` folders;
   - `assets/disc/`: the disc's other files and its layout (`iso.json`, `iso_meta.bin`);
   - `assets/converted/`: WAV audio and MP4 video.
2. Edit or replace files under `assets/` (sizes may change).
3. Build the disc (about 3 minutes):

   ```
   python3 tools/assets/build.py
   ```

   This repacks the archives into `build/disc/USR/` and writes the disc image to `build/`.
   Every output is reported as "identical to the original" or "modified": an unmodified tree
   rebuilds the original image byte for byte.

The executable on the built disc is `build/SLUS_209.98` when it exists (the executable built
from source by `tools/build.py`, see [BUILDING.md](BUILDING.md)), else the disc's own copy.

The game cannot play WAV or MP4: replacement audio and video must be encoded back to ADX and
Sofdec. A given directory of disc files (instead of an image) also works for extraction, but
then only the archives are rebuilt.

## How the disc is rebuilt

The image is ISO9660 with a UDF 1.02 bridge, like other PS2 DVDs. `tools/iso.py` keeps every
file where it was unless a file in the same contiguous run changes size; then that run is packed
again (the data files at the outer edge stay end-aligned) and each moved file's ISO9660 record
and UDF file entry (with its CRC) is rewritten. The image never changes size: there is about
3 GB of free space between the drivers and the data files. The game opens files by name
(`cdrom0:\...` paths and `CACHE.LST`), never by sector number, so moving files is safe.

`python3 tools/assets/selftest.py` checks all of this after a change to the tools: every
bundle rebuilds identically, the unmodified disc rebuilds identically, and a disc with grown and
shrunk files is consistent (both file systems agree, every UDF CRC is valid, every file reads
back exactly). `python3 tools/iso.py check <image>` checks any image.

Modified discs are verified structurally (and read back correctly through Windows' own disc
reader); they have not been tested on a console or emulator yet.

## Tools

| Tool | Does |
|---|---|
| `extract.py <image.iso>` | All of the below in one go. `--no-bundles` keeps bundles packed, `--no-convert` skips WAV/MP4. |
| `build.py` | Repacks every `assets/<ARCHIVE>/` and builds the disc image in `build/`. `--elf` picks the executable. |
| `selftest.py` | Round-trip and modded-disc checks (needs about 5 GB of scratch space). |
| `../iso.py extract/build/check` | The disc image itself. |
| `afs.py list/extract/pack/verify` | One AFS archive. `verify` rebuilds it in memory and compares. |
| `amb.py list/extract/pack/verify` | One AMB bundle (nested bundles included). `list` prints the tree. |
| `media.py [paths]` | ADX to WAV (music keeps its loop points in a `smpl` chunk) and Sofdec to MP4. |

## What is on the disc

| Disc file | Contents |
|---|---|
| `ADX_USA.AFS` (667 MB) | 4,540 ADX sounds: voices, music (60 looping tracks, entries 0122–0144 and 4179–4266) and effects. |
| `DATA_CMN.AFS` (470 MB) | Shared game data: bundles, textures, models, motion, scripts, 14 short Sofdec clips, sound banks. |
| `DATA_USA.AFS` (155 MB) | Region-specific data: mostly textures (2,555 `#AMT`), plus bundles and animation data. |
| `USR/*.SFD` | Full-motion videos (opening, ending), converted to MP4 in `assets/converted/disc/`. |
| `DUMMY.DAT` | Filler at the end of the disc. |
| `SLUS_209.98` | The game program, which `src/` reconstructs. |
| `MODULES/*.IRX` | I/O processor drivers (sound, controller, memory card). |

Archive entries have no names: the game refers to them by index, so files are named
`<index>.<ext>`. The extension comes from the content.

## Formats

| Ext | Format | Status |
|---|---|---|
| `.afs` | CRI AFS archive | **Done**: extract and byte-identical rebuild (`afs.py`). |
| `.amb` | Dimps bundle (`#AMB`, version 3) | **Done**: extract and byte-identical rebuild (`amb.py`). |
| `.adx` | CRI ADX audio | **Readable**: WAV via ffmpeg. Not encrypted. |
| `.sfd` | CRI Sofdec video (MPEG-1 512×448, ADX audio) | **Readable**: MP4 via ffmpeg. |
| `.hd` + `.bd` | Sony sound bank (header `IECS`, samples in the preceding entry) | Raw. |
| `.amt` | Texture set | Raw; next to decode. |
| `.amo` | Model (contains `#AMG` geometry chunks) | Raw. |
| `.amm`, `.ama`, `.amk`, `.bsk`, `.ska`, `.mta` | Motion, skeleton | Raw. |
| `.ame`, `.atr`, `.ast`, `.ase`, `.awv` | Effects | Raw. |
| `.spx` | Script (`#SPX ver 0.01`) | Raw; the script interpreter is in the decompiled code. |
| `.bpl`, `.lst`, `.aml`, `.amc`, `.amp`, `.bcm`, `.bfc`, `.mad`, `.mas`, `.mdd` | Tables and lists (roles not yet known) | Raw. |

### AFS layout

`"AFS\0"`, entry count, then one `(offset, size)` pair per entry. The header area is 0x80000
bytes. Each entry starts at the previous entry's end rounded up to 2048 bytes, and empty
entries take no space. The last 8 bytes of the header are the unused file-name directory
pointer: offset = last entry's offset + max(2048, its size rounded up to 2048), and size 0.
The file ends at the last entry's end, rounded up to 2048. Padding is zero.

### AMB layout

```
0x00  "#AMB"  0x20  0  3 (version)
0x10  count n, table offset 0x20, data offset 0x20+16n, name table offset (0 = no names)
0x20  n entries: (offset, size, type, 0); an unused slot is all zero
data  entries in order, each at the previous end rounded up to 16 bytes, zero padding
names optional, right after the data: n slots of 32 bytes, e.g. ".\bind\sp16grp.amt"
```

`type` tells the loader what the entry holds: 1 `#AMO`, 2 `#AMT`, 3 `#AMM`, 4 `#AMP`,
5 `#AMC`, 6 `#AML`, 8 `#SPX`, and 0xFFFFFFFF for everything else. Bundles nest; 92 nested
bundles (effect sets) carry their original file names, which `amb.py` uses for file names.

Sonic 4 and Sonic Generations 3DS, also developed by Dimps, use the same AMB container family;
their community tools (AMBPatcher, AMBExtract) are useful reference for the container.

## Next

1. `#AMT` textures to PNG and back.
2. Models, motion and effects, from the game's loader code as it is decompiled.
3. Sound banks (`.hd`/`.bd`) to WAV.
4. Test a modded disc in an emulator (PCSX2) and on hardware.
