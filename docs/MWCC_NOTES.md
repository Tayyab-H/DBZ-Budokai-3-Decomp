# MWCC 3.0b52 notes (PS2 Emotion Engine)

These notes describe how the compiler that built *Budokai 3* turns C into machine code. They
were collected while reconstructing the game's code. Entries marked **verified** were
observed in this executable. **Heuristic** entries are general experience with MWCC and
MIPS: useful to try, but not established facts about this game.

## The compiler

- The game code was built with Metrowerks CodeWarrior for PS2, MWCC 3.0b52 (build 030722).
  Builds 3.0b38, b50 and b52 emit identical code, and 3.0.3 differs in small ways. Flags
  depend on the address range: `0x0012C360`–`0x0014E5D0` uses `-O2,p -relax_pointers`,
  and `0x001A1E80`–`0x003108F8` uses `-O3,p -relax_pointers`. `,p` means optimise for
  speed. Write the comma: MWCC reads `-O2p` differently. (verified)
- The library code (Sony SDK, CRI, C runtime) was built with Sony's EE-GCC 2.96 (`-O2 -G0`)
  and linked by the same linker. (verified)
- MWCC saves callee-saved registers with **`sq`/`lq`** (128-bit) and `$ra` with `sd`/`ld`.
  A function that saves `$s0`–`$s7` with **`sd`** was built with GCC. (verified)
- `move` appears as `daddu $x, $y, $zero`. (verified)
- Simple float constants (`0.75f`, `3.5f`) are built inline with `lui` + `mtc1` and need no
  data. (verified)
- Strings go to `.data`, or to `.sdata` (reached through `$gp`) when small. A `switch` with
  dense cases becomes a `.rodata` jump table (`lw` + `jr`). (verified)

## Branch-target padding

In speed mode (`,p`), MWCC 3.0b38–b52 pads branch targets to 8-byte boundaries with a `nop`
just before the label, because the EE fetches instructions in aligned pairs. Across the
game's 4,248 MWCC functions, 88% of branch targets (11,289) are padded. No build or mode
without `,p` ever pads. (verified)

Whether a label is padded depends on the instructions next to it. Both compilers rarely pad
after `add.s`, `cvt.s.w` or `lwc1`. So a missing or extra `nop` before a label usually means
the instruction before the label differs: the last statements of the block are in another
order, or the value computed there has another type. (verified)

Inside loops, a `nop` between `slt` and the backward branch is the EE short-loop workaround
(`padloop`), which is on by default. (verified)

## The FPU accumulator

MWCC uses the EE's `mula.s`/`madd.s`/`msub.s`/`adda.s` only when products are combined in
**one expression** (verified):

| C (all `float`) | MWCC 3.0b52 `-O3,p` |
|---|---|
| `r = a*b + c*d;` | `mula.s`, `madd.s` |
| `r = a*b - c*d;` | `mula.s`, `msub.s` |
| `r = a*a + b*b + c*c;` | `mul.s`, `mul.s`, `adda.s`, `madd.s` |
| `r = a*b; r += c*d;` (two statements) | `mul.s`, `mul.s`, `add.s` (no accumulator) |
| `x / sqrtf(y)` | `sqrt.s`, `div.s` (never `rsqrt.s`) |

`rsqrt.s` in the game comes from some other construct, not yet identified. `-fp` accepts
only `off` and `single`, so no flag is responsible.

## No doubles

The EE has no double-precision FPU. A `double`, or an unsuffixed literal (`0.5` instead of
`0.5f`), turns into calls to software helpers (`fptodp`, `dptofp`, `litodp`, `_d_add`,
`_d_mul`, `_d_cmp`, ...). The game's code uses `float` throughout. Likewise, `s64`/`u64`
where 32-bit types were meant produce extra `dsll32`/`dsra32` pairs. A few 64-bit values
are real, such as counters and bitfields. (verified)

## Calls and parameters

- **Tail calls.** `j callee` at the end of a function, with the last argument set up in the
  delay slot, is an ordinary call written as the function's final statement. (verified at
  `0x001E2180`, `0x0022C550`)
- **`b` instead of `j` for a tail call** means the callee was in the same original source
  file. Compiled alone, the call becomes `j`. (verified at `0x0012EFF0`)
- **Unused leading parameters.** A function that reads its object from `$a1` instead of
  `$a0` has an unused first parameter: `f(void *unused, void *obj)`. (verified at
  `0x0025DB40`, `0x0025DB70`)
- **Prototypes matter.** A call through a declaration without parameters (`T f();`)
  promotes `char`/`short` arguments, which shows up as extra extension instructions at the
  call. (heuristic)

## Globals

The pair `lui` + `addiu %lo(sym)` comes from a **symbol**. A constant address (an integer
cast) compiles to `lui` + `ori` instead. Globals are declared `extern T D_XXXXXXXX[N];` and
used by name. (verified at `0x0029D690`, `0x0029D730`)

Whether a global is reached through `$gp` or `lui` depends on its size and section. A
mismatch there is a declaration question, not a code question. (verified)

## 16-byte copies through VU0

No C type makes MWCC copy through the `$vf` registers: a struct or `u128` copy gives
`lq`/`sq`. Where the game copies with `lqc2 $vf1` + `sqc2 $vf1`, the original source used
VU0 macro code, written here as a labelled block (verified; see `docs/SOURCE.md`):

```c
    /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
```

Moving a float into a VU register (`mfc1` then `qmtc2`) also needs such a block: every C
spelling of a float's bit pattern (casts, unions, `memcpy`) compiles to a store and load
through memory instead. MWCC inserts the hazard `nop` between the two instructions itself.
(verified)

## Locality

- Swapping the declaration order of two locals changed the compiled code in only 14 of 79
  trials. (measured)
- Deleting one statement changes a median of 9 instructions. 69% of such changes stay
  within two contiguous regions, and 4% cascade register changes through the whole
  function. (measured)
- Stack offsets are the exception: the frame layout depends on the whole set, size and
  order of stack locals and spills. (measured)

## What C produces what code

| Code | Usual C cause | Status |
|---|---|---|
| `andi 0xff`, `sll`/`sra 24`, `sll`/`sra 16` | `u8`/`s8`/`u16`/`s16` variables or fields (`sra` = signed) | heuristic |
| `lb`/`lh` versus `lbu`/`lhu` | Signedness of the loaded field | heuristic |
| `lq`/`sq` pairs copying memory | A whole 16-byte struct copy (`*dst = *src;`) | heuristic |
| `mula.s`/`madd.s`/`adda.s` | Products combined in one expression | verified |
| Calls to `fptodp`/`_d_*` | A `double` or unsuffixed literal | verified |
| `lw` + `jr` through a table | A dense `switch` | heuristic |
| Larger frame, more saved registers | A call inlined (`static inline`), or more values live across calls | heuristic |
