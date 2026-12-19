# Building

The build runs on Linux. On Windows, use WSL (Ubuntu works). It needs:

- Python 3.10 or newer (`python3`);
- your copy of the game (USA, SLUS-20998), as a disc image or the extracted `SLUS_209.98`;
- [wibo](https://github.com/decompals/wibo), a small loader that runs the original Windows
  compiler on Linux (tested with wibo 1.2.0, `wibo-x86_64`);
- the original Metrowerks CodeWarrior for PlayStation 2 tools, listed below.

Clone the repository inside the Linux file system (for example `~/dbzb3`), not on a Windows
drive under `/mnt/c`: the build writes thousands of small files and is much faster there.

## 1. The executable

```sh
python3 tools/setup.py "/path/to/DragonBall Z - Budokai 3 (USA).iso"
```

This reads `SLUS_209.98` from the image (an extracted `SLUS_209.98` works too), checks that
it is the USA retail executable, and copies it to `orig/`. Other releases are refused: the
code addresses differ between versions.

## 2. The toolchain

The compilers are not included in this repository and it does not distribute them. Obtain
them yourself. The decompilation community archives these exact versions under the names
below. Put them in `toolchain/` in this layout:

```
toolchain/
  wibo                                  (the wibo-x86_64 binary, chmod +x)
  mwcps2-3.0b52-030722/mwccps2.exe      compiler for almost all of the game
  mwcps2-3.0.3-020716/mwccps2.exe       compiler for a few functions
  mwcps2-3.0.3-020716/asm_r5900_elf.exe assembler
  mwldps2-2.4-001213/mwldps2.exe        linker
```

The build checks each file's SHA-256 and stops if a tool is not the expected version:

| File | SHA-256 |
|---|---|
| `mwcps2-3.0b52-030722/mwccps2.exe` | `4a9d1289d2b444e240d79dd7f579eb2c0179f15d191fe51c0ac7d387e6de646c` |
| `mwcps2-3.0.3-020716/mwccps2.exe` | `c894c769efbce7938f7c334ee408e6e3c1fae2da033e02cbdecfe9f88210f236` |
| `mwcps2-3.0.3-020716/asm_r5900_elf.exe` | `0553857c9391ba6f550c846869d1b7491c5c13c72e12812d75d59fe54d4316fb` |
| `mwldps2-2.4-001213/mwldps2.exe` | `9d161412e67bb96d3b0c6f75b89eb9ebc2b7601215cbd2565c6cb814c40e2737` |
| `wibo` (1.2.0, x86_64) | `13f86a2d618f0dbe67179d349625345eabf9b46450295cb4c904e49f6aff85af` (another wibo version gives a note, not an error) |

If your tools live elsewhere, write their paths in `toolchain.json` (ignored by git) instead:

```json
{
  "wibo": "/opt/wibo/wibo-x86_64",
  "compilers": {
    "mwcps2-3.0b52-030722": "/opt/mw/3.0b52/mwccps2.exe",
    "mwcps2-3.0.3-020716": "/opt/mw/3.0.3/mwccps2.exe"
  },
  "assembler": "/opt/mw/3.0.3/asm_r5900_elf.exe",
  "linker": "/opt/mw/ld-2.4/mwldps2.exe"
}
```

## 3. Build

```sh
python3 tools/build.py
```

The build:

1. compiles each function listed in `config/build.json` on its own, from its file in `src/`;
2. places each one at its original address;
3. copies every other byte of the program from `orig/SLUS_209.98`;
4. links everything with the original linker;
5. applies the same strip step as the shipped file;
6. compares the result with your executable.

The last line reads:

```
build/SLUS_209.98: identical to the original (... functions / ... bytes built from C; ... s)
```

A first build takes under a minute on a modern machine. Compiled objects are cached in
`build/cache/`, so later builds only recompile what changed. `--jobs N` sets the number of
compiler processes (default: all CPUs).

If you have changed code, the result is expected to differ: use `--no-verify` to write it
anyway (see [MODDING.md](MODDING.md)).

## Troubleshooting

- **`orig/SLUS_209.98 not found`**: run `tools/setup.py` first.
- **`is not the USA retail executable`**: only SLUS-20998 is supported.
- **`missing tool` / `is not the expected version`**: check the layout and hashes above.
- **`wibo ... Permission denied`**: `chmod +x toolchain/wibo`.
- **A function "compiled to N bytes; it has M at its address"**: a changed function grew
  past its original size (see [MODDING.md](MODDING.md)).
