<div align="center">

# 🐉 DBZ Budokai 3 Decomp

**The source code of *Dragon Ball Z: Budokai 3* (PS2, USA), wished back into existence one function at a time.**

*Readable C that compiles to exactly the same machine code as the game.*
*For modders, researchers, preservationists, and the endlessly curious.*

</div>

---

## 🔮 What is this?

When a game ships, its source code usually vanishes into the Other World. All that's left is
the executable, millions of bytes of MIPS machine code that only a PlayStation 2 can love.

This project brings the code back. Every function in `src/` is hand-written C that, fed to
the very same compiler the developers used, produces the **exact same bytes** as the original
game. That isn't "close enough" or "roughly equivalent". It's identical, checked on every
build.

That means you can:

- 📖 **read** how the game actually works: combos, scripts, animation, menus, audio, the lot;
- 🔧 **change** it and build your own version of the game;
- 🔬 **study** it with real names, real structures and real control flow instead of raw
  disassembly.

> **No game included.** There's no game code, data, art, audio or disc image in this
> repository. You bring your own legally obtained copy, and the build takes everything it
> needs from it on your own machine.

## ⚡ Power level

<!-- status -->
![Power level](https://img.shields.io/badge/game%20code%20excluding%20known%20PS2%20libraries-80.72%25-orange?style=for-the-badge)

```
POWER LEVEL  ████████████████░░░░  80.72%
```

```
PROJECT GAME CODE       ████████████████░░░░   80.7%   excluding known PS2 libraries
PUBLIC GAME CODE        ████████████████░░░░   79.9%   bytes exported as C
OVERALL CODE            ███████████████░░░░░   75.2%   all tracked function-body bytes
GAME FUNCTIONS          ███████████████████░   93.5%   functions rebuilt as C
REAL NAMES              █████░░░░░░░░░░░░░░░   24.3%   functions with real names

SAIBAMEN   under 256 B  ███████████████████░   97.4%   2,626 of 2,693 functions
ELITES     256 B-1 KB   ██████████████████░░   90.4%   1,486 of 1,609 functions
BOSSES     1 KB and up  ███████████░░░░░░░░░   56.1%   205 of 316 functions
```

| Scouter reading | |
|---|---|
| Game code excluding known PS2 libraries (project-wide) | **1,597,888** of 1,979,564 bytes (80.72%) |
| Public game code rebuilt as C | **1,287,408** of 1,611,792 bytes (79.9%) |
| Overall project code (libraries included in denominator) | **1,597,888** of 2,125,864 bytes (75.16%) |
| Game functions rebuilt as C | **4,317** of 4,618 (93.5%) |
| Small functions (under 256 bytes) | **2,626** of 2,693 (97.4% of their 295,372 bytes) |
| Medium functions (256 bytes to 1 KB) | **1,486** of 1,609 (90.4% of their 761,492 bytes) |
| Large functions (1 KB and up) | **205** of 316 (56.1% of their 554,928 bytes) |
| Functions with real names | **1,120** of 4,618 (24.3%; the rest still answer to `FUN_xxxxxxxx`) |
| Structures recovered | **1,935** (in `include/dbz_types.h`) |
| Rebuilds the original byte for byte | **Yes**, every time |

_Last updated: 01 January 2027._

_Project-wide figures describe the decompilation at this export snapshot; public figures describe the source included in this repository._
<!-- /status -->

The function count runs ahead of the byte count because the small fry fall first. What's
left is mostly the big ones: the final forms with thousands of instructions each. The
repository is updated as more of the game is rebuilt.

Anything not yet rebuilt as C (and the third-party libraries the game was built with) is
copied from your copy of the game when you build, so the build always produces a complete,
working executable.

## 🗺️ What you can do with it

| You want to... | Go here |
|---|---|
| Build the game's executable from source | [Quick start](#-quick-start) and [docs/BUILDING.md](docs/BUILDING.md) |
| Change the game's code | [docs/MODDING.md](docs/MODDING.md) |
| Unpack and repack music, voices, sound effects, textures, scripts, videos and archives | [docs/ASSETS.md](docs/ASSETS.md) |
| Find a function or a piece of data by address | [`config/functions.csv`](config/functions.csv) (your Dragon Radar) and [`config/data_symbols.txt`](config/data_symbols.txt) |
| Understand what you're reading | [docs/SOURCE.md](docs/SOURCE.md) |
| Learn how the original compiler thinks | [docs/MWCC_NOTES.md](docs/MWCC_NOTES.md) |
| Look up a structure's layout | [`include/dbz_types.h`](include/dbz_types.h) |

## 🎒 What you need

- **Your own copy of the game:** *Dragon Ball Z: Budokai 3*, PlayStation 2, **USA release
  (SLUS-20998)**, as a disc image you made yourself. The setup checks the executable's
  fingerprint and politely refuses any other version.
- **Linux, or WSL on Windows**, with **Python 3.10+**.
- **[wibo](https://github.com/decompals/wibo)**, a tiny loader that runs the original
  Windows compiler on Linux.
- **The original Metrowerks CodeWarrior for PS2 tools**: compiler, assembler and linker.
  They're not included here, so you'll need to track them down yourself. The exact versions
  and their checksums are listed in [docs/BUILDING.md](docs/BUILDING.md).

## 🚀 Quick start

```sh
# 1. Hand over your disc image. The executable is checked and copied into orig/.
python3 tools/setup.py "DragonBall Z - Budokai 3 (USA).iso"

# 2. Put the toolchain in toolchain/ (see docs/BUILDING.md), then build.
python3 tools/build.py
```

If all is well, the last line reads:

```
build/SLUS_209.98: identical to the original (N functions / N bytes built from C; 26 s)
```

That's the whole game program, rebuilt from source and checked byte for byte against yours,
in under a minute. Later builds only recompile what you changed.

## 🔧 Modding in 30 seconds

**Data and assets** (music, voices, sound effects, textures, scripts, video, archives):

```sh
python3 tools/assets/extract.py "DragonBall Z - Budokai 3 (USA).iso"   # unpack into assets/
# ...edit or replace files in assets/...
python3 tools/assets/build.py                                          # new disc image in build/
```

**Code:** edit any function in `src/`, then:

```sh
python3 tools/build.py --no-verify    # builds your modded build/SLUS_209.98
python3 tools/assets/build.py         # puts it on a disc image
```

The build tells you exactly which functions now differ from the original. A few rules of the
Hyperbolic Time Chamber, for now:

- ⚠️ **A function can't grow** past its original size. Shrinking is fine.
- ⚠️ **A function can't change its own constant data**: string literals, `switch` tables, or
  stored float constants. Integer constants, logic, calls and any existing global or table
  are all fair game.

A future version will add room for brand-new code and data. The details, and some
workarounds, are in [docs/MODDING.md](docs/MODDING.md).

**Sharing your mod:** share a **patch** (for example an xdelta), never the game files or a
disc image. Everyone applies it to their own copy. This is only for the time being. Once the game has been fully decompiled, we 
will make a dedicated mod launcher to allow for multiple mods to be stacked and any conflicts noted. 

## 🏯 The lay of the land

```
src/            the game's C, grouped by subsystem (audio_routes/, tcb_scheduler/, ...)
  region_XXXX/  functions grouped by address while their subsystem is still unknown
  unsorted/     functions named <address>_<name>.c
include/        shared headers, plus dbz_types.h (the recovered structures)
config/         build.json: what gets compiled where and how
                functions.csv: every function in the executable (address, size, name, status)
                data_symbols.txt: known data (name, address)
tools/          setup.py, build.py, iso.py, and assets/ for the disc's data
docs/           building, modding, reading the source, asset formats, compiler notes
```

## 🧪 How the build works

The original executable is like a fused warrior: half rebuilt C, half original bytes, stitched
together at precise addresses.

1. Every function in `config/build.json` is compiled **on its own**, with the original
   **MWCC 3.0b52** compiler and the flags the developers used.
2. Each one is placed at its **original address**.
3. Everything in between (functions not yet rebuilt, Sony/CRI library code, data) is copied
   from **your** executable.
4. The original **linker** joins it all, the same strip step as the shipped file is applied,
   and the result is compared with your executable.

## 📜 Reading the code: a field guide

- `reset_audio_routes`, `create_bg_cross_fade_tcb`: names this project gave to functions
  whose purpose was worked out. (The developers' own names are lost to time.)
- `FUN_0029d690`: a function whose name hasn't been figured out yet. The number is its
  address.
- `D_00454280`, `g_...`: data at that address.
- `var_s0`, `temp_v0`, `arg1`: locals and parameters not yet named, labelled after the
  register the original used.
- `M2C_FIELD(p, s32 *, 0x1C)`: "the `s32` at offset `0x1C` of `p`", for an object whose
  struct hasn't been declared yet.
- `/* VU0 macro code */ asm { ... }`: instructions for the PS2's vector unit, which C can't
  express.

More in [docs/SOURCE.md](docs/SOURCE.md).

## ❓ FAQ

**Is the game in here?** No. Not the code, not the data, not the assets. You need your own
copy, and the build reads it locally.

**Is this a PC port?** No. It builds the PlayStation 2 executable. Play the result in an
emulator such as [PCSX2](https://pcsx2.net), or on real hardware. A complete decompilation is
the first step any port would need, though. 👀

**PAL or Japanese versions?** Only the USA release (SLUS-20998) for now.

**Can I contribute?** This is a one-person training arc, so pull requests aren't accepted.
Feel free to fork it and go wild.

**Why are so many names `FUN_something`?** Getting the code to match comes first. Naming and
commenting everything properly is planned once the C is complete, when the whole picture is
clear.

**What about the Sony, CRI and C-library parts of the executable?** They're third-party
libraries, not the game's own code, so they stay out of this repository. The build copies
them from your executable.

## 🎁 Free to use

Everything written for this project (the C, the tools, the docs, the maps) is free for anyone
to use, copy, modify and share however they like. No permission needed and no strings
attached.

## ⚖️ The small print

This is an unofficial fan project. It is not affiliated with or endorsed by Bandai Namco,
Dimps, Atari, Toei Animation, Shueisha or Bird Studio. *Dragon Ball*, *Dragon Ball Z* and
*Budokai* belong to their respective owners. Please don't ask for, share or link copies of
the game, its executable or disc images. See [NOTICE](NOTICE) for what is and isn't here.

<div align="center">

*Gather all seven... functions? There are a few more than seven.* 🟠

</div>
