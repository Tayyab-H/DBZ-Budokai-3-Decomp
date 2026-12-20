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

A given directory of disc files (instead of an image) also works for extraction, but then only
the archives are rebuilt.

## Editing

The game reads only its own formats, so an edited WAV, PNG or text file goes back through the
matching tool, which writes into `assets/`; `build.py` then makes the disc. Each tool leaves
anything you did not change byte-identical.

- **Music and voices** (`.adx`): edit the WAV that `extract.py` wrote to `assets/converted/`,
  then encode it over the original, keeping its loop:
  `python3 tools/assets/adx.py encode edited.wav assets/ADX_USA/0122.adx`
  (loop points come from the WAV's `smpl` chunk; `--loop START END` or `--no-loop` overrides).
- **Sound effects** (sound banks, `.hd` + `.bd`): `soundbank.py extract <bank.hd>` writes one
  WAV (and `.vag`) per sample to `assets/converted/.../<name>.bank/`; edit or replace any of
  them, then `soundbank.py pack <that folder>`.
- **Textures** (`.amt`): `amt.py extract <file.amt>` writes one PNG per texture to
  `assets/converted/.../<name>.textures/`; paint over them (same width and height), then
  `amt.py pack <that folder>`. Find a texture by extracting a folder of `.amt` files, e.g.
  `amt.py extract assets/DATA_USA`, and browsing the PNGs.
- **Scripts** (`.spx`): `spx.py disasm <file.spx> out.txt`, edit the text,
  `spx.py asm out.txt <file.spx>`.
- **Video** (`.sfd`): no Sofdec encoder yet; videos can be watched as MP4 but not replaced.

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
| `adx.py info/check/encode` | WAV to ADX in the exact layout of the game's own files, loop points included (from the WAV's `smpl` chunk or `--loop`). `check` validates any ADX against that layout. |
| `soundbank.py list/extract/pack/verify` | Sound banks (`.hd` + `.bd`): every sample to WAV and `.vag`, and back. Edit a WAV, `pack`, rebuild the disc. |
| `amt.py list/extract/pack/verify` | Texture sets (`.amt`) to PNG and back. Paint over a PNG, `pack`, rebuild the disc. |
| `spx.py disasm/asm/verify/stats/usage/commands` | Scripts (`.spx`) to assembly text and back, byte-identical; `cmd` lines name the game command they run. `usage` shows how scripts call each command. |
| `formats.py inventory/tree` | Every format on the disc with counts and sizes; the pointer structure of each file, from the game's own loaders (below). |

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
| `.adx` | CRI ADX audio | **Done**: WAV via ffmpeg (`media.py`), WAV to ADX with loops (`adx.py`). Not encrypted. |
| `.sfd` | CRI Sofdec video (MPEG-1 512×448, ADX audio) | **Readable**: MP4 via ffmpeg. |
| `.hd` + `.bd` | Sony sound bank (header `IECS`, samples in the preceding entry) | **Done**: samples to WAV/VAG and back, byte-identical when unedited (`soundbank.py`). |
| `.sq` | Sony sound sequence (`SCEISequ`; older extractions named these `.hd`) | Raw. |
| `.amt` | Texture set: 4/8-bit palette textures for the GS | **Done**: PNG and back, byte-identical when unedited (`amt.py`). Same size and format only, for now. |
| `.amo` | Model; its children are `#AMG` geometry files (3,917 in 466 models) | Pointer structure mapped. |
| `.amm`, `.ama`, `.amk`, `.bsk`, `.mta` | Motion, animation sets, skeletons | Pointer structure mapped. |
| `.ska` | Skeleton (1 file) | Raw. |
| `.ame` | Effect: a binary tree of nodes | Pointer structure mapped. |
| `.atr`, `.ast`, `.ase`, `.awv` | Effect tracks; the header names a character (`GOK`, ...) | Raw. |
| `.spx` | Script (`#SPX ver 0.01`): bytecode for the game's script machine | **Done**: assembly text and back, byte-identical, editable (`spx.py`). Command names follow the decompilation. |
| `.amc`, `.aml`, `.amp`, `.bcm` | Descriptor tables (roles not yet known) | Pointer structure mapped. 49 `.aml` files are 5-byte placeholders. |
| `.bpl`, `.lst` | Tables (roles not yet known) | No pointers (the game's loader is empty). |
| `.bfc`, `.mad`, `.mas`, `.mdd`, `.cpu`, `.apl` | Tables (roles not yet known) | Raw. |

### Audio

**ADX** (`ADX_USA.AFS`, and `adx.py`). 4,495 of the 4,540 files use one version-4 layout; 45
short one-shots use version 3 (data at `0x24` instead of `0x28`). One-shots end with an
18-byte end frame (`0x8001`, then the count of zero bytes that follow). The 60 looping music
tracks are laid out for streaming from disc: the stream starts with up to 31 silent samples so
the loop start is a multiple of 32 (the count is stored at `0x20`); the header is padded so the
loop start's byte offset is a multiple of 2048; the loop end byte is the data offset plus
`ceil(loop end / 32)` frames; and the end frame's padding makes the file a multiple of 2048
bytes. `adx.py check assets/ADX_USA` confirms all 4,540 files follow this, and `adx.py encode`
writes it (frames from ffmpeg's ADX encoder, which uses the same 500 Hz coefficients). A WAV
made by `media.py` and encoded again comes out the same size, with the same loop points and
header apart from the sample count.

**Sound banks** (`soundbank.py`). 66 banks hold 3,611 samples in SPU ADPCM (16-byte frames of
28 samples). Only the `SCEIVagi` chunk locates samples (body offset, sample rate, loop flag);
the rest of the header refers to samples by number, so samples can change length. Every sample
starts with a silent frame; a one-shot ends with a frame flagged 1 and a silent frame flagged 7;
a looping sample flags its frames 2, its loop start 6 and its last frame 3, so loops sit on
28-sample boundaries. `extract` leaves the silent frames out of the WAVs and `pack` adds them
back. The decoder uses the SPU's rounding (PCSX2, psx-spx); ffmpeg's PSX decoder rounds
differently and drifts from it by a few units.

### Textures

3,482 `#AMT` files hold 22,463 textures, stored ready for the GS: 12,872 with 4-bit indices
(16 colours), 9,589 with 8-bit indices (256 colours) and two in 32-bit colour. The record layout
is in the docstring of `amt.py`. Points that matter when converting:

- Pixels are stored row by row, not in the GS's swizzled block order. In 4-bit textures the
  left pixel of each pair is the low nibble.
- A 256-colour palette is stored in the GS's CSMODE 1 order: in every 32 entries, 8-15 and
  16-23 are swapped. The game's code never reorders palettes, so the files hold that order
  already. (Checked by rendering: with the swap, gradients are smooth; without it, noise.)
  16-colour palettes are in plain order.
- Alpha follows the PS2 convention, `0x80` = opaque. About 6% of palette entries hold larger
  values; `amt.py` doubles alpha for the PNG and keeps each original entry whose displayed
  colour did not change, so those survive editing.
- No two textures share a palette or pixel data, so editing one never changes another.

`amt.py verify` takes every texture through PNG and back: 3,482/3,482 files identical. PNGs
re-saved by a paint program (as palette or true colour) also come back identical when
unchanged. Painted changes go in at the painted pixels only; new colours take palette entries
no pixel uses any more (repeated colours are merged first), and an image with more colours than
the palette holds is refused. The header's TW/TH fields are not always the size rounded up to a
power of two, and how the game places textures in GS memory is not understood yet, so a
texture's size and format cannot change.

### Scripts

1,563 `.spx` files are bytecode for a small virtual machine, `run_script_vm_thread`
(`0x0014A7C0`): character actions, and other game logic not mapped yet. `spx.py` turns each
into assembly text and back into the same bytes; `verify` checks all of them (1,563/1,563).
The instruction set, operand encoding and syntax are in the docstring of `spx.py`. What the
decompiled machine showed:

- The header is the version string, the entry-table offset (`0x20`), the code offset
  (`0x20 + 4n`) and the entry count `n`; entries are code offsets, `-1` for none.
- Each thread has 16 word registers and 16 float registers. `r8` is the code base, `r9` the
  program counter, `r10` the restart point and `r11` the stack pointer.
- The opcode byte's high nibble picks a page of handlers and the low nibble a slot. The pages
  overlap one list of 84 handlers, so most instructions have two or three encodings. The game's
  scripts use only the highest; lower ones turn up only where data is decoded as code, which is
  how `spx.py` finds the 30 KB of data (strings, word tables) among 38.9 MB of code.
- Operand tokens are a mode nibble and a register nibble: register, 8/16/32-bit immediate,
  `[r]`, `[r+s8]`, `[r+s16]`, `[r+r]`. The compiler often emits wider immediates than needed
  (`pushf` always 32-bit), so the text keeps explicit widths (`:16`, `:32`) where they differ.
- Game commands go through `cmd rN`: the handler returns `(N << 8) + 7`, and the machine calls
  command `N` from a table of 16-entry pages. Scripts call them as
  `push args ; mov N, r2 ; cmd r2 ; add 4*args, r11`, and call code as `mov L, r2 ; call r2`.
  All 50,416 jump and call operands resolve statically, so `spx.py` labels them and code can
  grow or shrink.
- There are two command tables: character actions (`0x0044A120`, 427 handlers) and a second
  one used by three other systems (`0x00454680`, 280 handlers; its role is not yet known). Some
  pages are filled while the game runs. 248 scripts fit only the character table, 3 only the
  other, 2 neither, and 1,310 fit both (the tables line up page by page, so their numbers alone
  cannot decide); `spx.py` names a table only when one fits, and `--table` picks one otherwise.
  `spx.py commands` regenerates `spx_commands.json` from the game program and the project's
  current function names.
- Command handlers are `handler(unused, ScriptVmContext *ctx)` and read their arguments through
  `r11`, so `arguments[0]` is the value pushed last. Results come back in `r0` or `f0`.
- Names written for the commands themselves go in `tools/assets/spx_command_names.json`
  (name, arguments, a one-line description, confidence and evidence; checked by
  `spx.py check-names`) and replace the handler names in the disassembly. `spx.py usage` shows
  how the scripts call a command, which is the place to start.

Not yet known: whether game commands take code offsets as plain numbers (if one does, moving
the code it names would break; same-size edits are always safe).

### How the game loads its formats

The game reads most data files into memory whole, then *relocates* them: a loader per format
turns the file's stored offsets into memory pointers, in place, and overwrites the leading `#`
of the tag with `!` so it is never done twice. The loaders sit in one table keyed by tag
(`AMG AMT AMM AMO AMC AML AMP` built in, `AMA AMB AMK AME AMV MTA BCM BSK BPL LST` registered at
start-up). An `#AMO` model's children are whole nested files, relocated by their own loader.
Offsets are relative to the start of the file they are in (a nested file's own start).

`formats.py` mirrors every one of these loaders (the docstring names each function), so the
words it reports as pointers are exactly the words the game rewrites. Its `inventory` walks all
9,800 files that have a loader: about 1.48 million pointers, every one 4-byte aligned and inside
its own file. `tree <file>` lists one file's pointers and the regions they divide it into, which
is the quickest way into a format's layout. Two observations so far:

- The common header of the `#AM?` family is the tag, the header size (`0x20` or `0x30`), 0 and
  a version; the count and offset fields start at `0x10`.
- `#AMA` holds binary trees of 32-byte nodes: two children (`+0x4`, `+0x8`), the parent
  (`+0xC`, checked: all 1,994 child links on the disc point back) and a data block (`+0x10`).
  The table at `+0x14` indexes the nodes.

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

1. Textures of a new size or format (needs the GS memory layout from the decompiled code).
2. Name the script commands (`tools/assets/spx_command_names.json`).
3. Models, motion and effects, from the game's loader code as it is decompiled.
4. Test a modded disc in an emulator (PCSX2) and on hardware.
