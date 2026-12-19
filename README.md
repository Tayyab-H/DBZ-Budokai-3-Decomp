# Dragon Ball Z: Budokai 3 decompilation

C source code for the PlayStation 2 game *Dragon Ball Z: Budokai 3* (USA, SLUS-20998). It
compiles with the original compiler to exactly the same machine code as the original game.
The repository also has tools to build the game's executable and disc image from it.

It is for modding, research and preservation. **You need your own copy of the game.** This
repository contains none of the game's code, data or assets (see [NOTICE](NOTICE)).

<!-- status -->
**Status:** 3,647 of the game's functions (788,264 of 1,611,800 bytes of game code, 48.9%)
are C. The rest of the executable is copied from your copy of the game when you build.
<!-- /status -->

## What you can do with it

- **Read how the game works.** Every function in `src/` is real C that the build compiles and
  checks against the original. Many names are still placeholders (`FUN_00123456`,
  `D_00456789`), and a naming and commenting pass is planned once the C is complete.
- **Build the executable.** `tools/build.py` compiles the C, copies everything else from your
  copy of the game, and checks the result. An unmodified tree rebuilds it byte for byte.
- **Mod the game.** Change functions, data and assets, then build a modded disc image. See
  [docs/MODDING.md](docs/MODDING.md).
- **Research.** The [function and data maps](config/) give the address, size and name of
  every function and of the known data. `include/dbz_types.h` holds structure layouts
  recovered from the code. [docs/MWCC_NOTES.md](docs/MWCC_NOTES.md) describes how the
  original compiler behaves.

## Quick start

On Linux, or WSL on Windows (full instructions in [docs/BUILDING.md](docs/BUILDING.md)):

```sh
python3 tools/setup.py "DragonBall Z - Budokai 3 (USA).iso"   # copies the executable into orig/
python3 tools/build.py                                        # builds build/SLUS_209.98
```

To unpack and rebuild the disc's data (audio, video, archives), see
[docs/ASSETS.md](docs/ASSETS.md).

## Layout

| Path | Contents |
|---|---|
| `src/` | The game's C, grouped by subsystem. Each function sits at the address listed in `config/build.json`. |
| `include/` | Shared headers. `include/libc/` holds minimal standard headers written for this project. |
| `config/build.json` | What the build compiles: each function's address, source file and compiler settings. |
| `config/functions.csv` | Every function in the executable: address, size, name, whether it is game or library code, and whether it is built from C yet. |
| `config/data_symbols.txt` | Names and addresses of known data. |
| `tools/` | `setup.py`, `build.py`, and the disc and asset tools (`iso.py`, `assets/`). |
| `docs/` | Building, modding, the source layout, the asset formats and compiler notes. |

More on reading the source is in [docs/SOURCE.md](docs/SOURCE.md).

## Scope

This repository covers the game's own code. The parts of the executable that come from the
libraries the game was built with (Sony's PS2 SDK, CRI Middleware's ADX and Sofdec, the C
runtime) are not reconstructed here. The build copies them from your executable.

## Legal

This is an unofficial fan project, not affiliated with Bandai Namco, Dimps, Atari, Toei
Animation, Shueisha or Bird Studio. Do not ask for, share or link copies of the game, its
executable or disc images. Share mods as patches, never as game files or disc images. The
tools and documentation are under the [MIT license](LICENSE); see [NOTICE](NOTICE) for what
it covers.

This repository is maintained by one person and does not accept contributions.
