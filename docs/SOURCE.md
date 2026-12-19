# Reading the source

## How it is organised

The game's executable is about 3.6 MB. Its code falls into address ranges, each built
differently:

| Addresses | Contents | Here |
|---|---|---|
| `0x00100000`–`0x0012C360` | Startup, Sony SDK, C runtime | copied from your executable |
| `0x0012C360`–`0x0014E5D0` | **Game code** (MWCC 3.0b52, `-O2,p`) | `src/` |
| `0x0014E5D0`–`0x001A1E80` | CRI ADX/Sofdec, Sony libraries | copied from your executable |
| `0x001A1E80`–`0x003108F8` | **Game code** (MWCC 3.0b52, `-O3,p`) | `src/` |
| `0x003108F8`– | Library code, then data and BSS | copied from your executable |

The game code was compiled with Metrowerks CodeWarrior for PS2 (MWCC 3.0b52) in speed mode
with `-relax_pointers`. A few functions use other optimisation levels or compiler versions,
set per function in `config/build.json`.

`src/` is grouped by subsystem, for example `src/audio_routes/`, `src/tcb_scheduler/`,
`src/character_animation_*`. Most files hold one function. Folders named `region_XXXX` hold
functions grouped by address (for example `region_0029` covers `0x0029xxxx`) whose subsystem
has not been worked out yet. `src/unsorted/` holds functions named `<address>_<name>.c`.

A file can contain declarations of the functions around it. It can also contain `static
inline` helpers, which the compiler inlines into callers. Each function is compiled on its
own, so one file's declarations never change another file's code.

## Names

- **Descriptive names** (`reset_audio_routes`, `create_bg_cross_fade_tcb`) describe what a
  function or variable was worked out to do. They are this project's names, not the
  original developers'.
- **`FUN_00123456`** is a function not yet named. The number is its address.
- **`D_00456789`**, **`g_...`** are data at that address. `config/data_symbols.txt` lists
  the known ones.
- **`var_s0`, `var_a3`, `temp_v0`, `arg0`** are locals and parameters not yet named. Their
  names come from the register the original used.

## Helper macros and types

Every file includes `m2c_prelude.h`. Its macros come from
[m2c](https://github.com/matt-kempster/m2c), the decompiler used for first drafts:

- `M2C_FIELD(p, T *, 0x1C)` is `*(T *)((s8 *)p + 0x1C)`: field `0x1C` of an object whose
  structure is not declared yet. Repeated offsets on the same pointer are the next candidates
  for a real `struct`.
- `M2C_UNK` is a 32-bit value of unknown type.

`common.h` defines the fixed-size types `s8`/`u8`, `s16`/`u16`, `s32`/`u32`, `s64`/`u64`,
`f32` and the 128-bit `u128`.

`include/dbz_types.h` holds structure layouts recovered by tracking how the code uses each
pointer. Field names come from matched code where known, otherwise `unk_<offset>`. The build
does not use it yet. It is a map for research, with every size checked by the compiler.

## VU0 blocks

The PS2's vector unit 0 runs instructions that C cannot express. Where the original uses
them, the C contains a short labelled block:

```c
    /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
```

These blocks contain only VU0 instructions, and their operands are C variables. About 170
files have one, mostly in vector and matrix maths.

## Data

Global data is declared `extern` in the C and placed by address. The build resolves every
name through `config/data_symbols.txt`, `config/functions.csv` and `config/build.json`.
String literals and other constants a function emits are checked against the original bytes
and placed at their original addresses. That is why a function cannot change them yet (see
[MODDING.md](MODDING.md)).
