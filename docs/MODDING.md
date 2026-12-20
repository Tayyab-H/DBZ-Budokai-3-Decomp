# Modding

There are two kinds of mod: changes to the game's **data and assets** (audio, video,
textures, scripts, tables in the archives) and changes to its **code** (the C in `src/`).
Both end in a disc image built from your own copy of the game.

## Data and asset mods

1. Unpack the disc: `python3 tools/assets/extract.py "<your image>.iso"`. This writes
   everything to `assets/` (about 6 GB).
2. Edit or replace files under `assets/`. Sizes may change.
3. Rebuild the disc: `python3 tools/assets/build.py`. This writes a new image to `build/`.

Music, voices, sound effects, textures and scripts convert to WAV, PNG and text and back; how
to edit each one is in [ASSETS.md](ASSETS.md#editing), along with the formats and tools.

## Code mods

Any function in `src/` can be changed:

1. Edit the function.
2. Run `python3 tools/build.py --no-verify`.

The build recompiles only what changed. It reports which functions now differ from the
original and writes `build/SLUS_209.98`. `tools/assets/build.py` then puts that executable
on the disc it builds.

For example, changing the clamp `if (sum > 0xFF) sum = 0xFF;` in
`src/animation_event_registry/average_animation_event_subscription_selectors.c` to `0x7F`
gives:

```
build/SLUS_209.98: DIFFERS from the original (3 bytes; 1 functions differ: average_animation_event_subscription_selectors)
```

### Current limits

The build puts every function back at its original address and leaves everything around it
untouched. That is what lets it reproduce the original exactly, and for now it brings two
limits:

- **A function cannot grow.** Its compiled code must fit in the bytes the original function
  had. A shorter function is fine: the leftover bytes stay as they were and are never
  executed. If a change makes a function too big, the build stops with "compiled to N bytes;
  it has M at its address". Move work into an existing function you don't need, or simplify
  the change.
- **A function cannot change its own constant data.** That covers string literals, `switch`
  jump tables, and floating-point constants the compiler stores in memory. All of it stays
  at its original address and must keep its original bytes. Changing such a string stops the
  build with "generated data ... differs from the original". You can still read and write
  any existing global or table, call any function, and change integer constants and logic.

A later version will add a section for new code and data at the end of the executable. That
will lift both limits.

Functions that are not yet in `src/` can still be patched as bytes. `config/functions.csv`
gives every function's address and size.

## Sharing a mod

Never share game files or disc images, modded or not. Share a patch that turns the original
into your version, so that others apply it to their own copy. For example, with
[xdelta3](https://github.com/jmacd/xdelta):

```sh
xdelta3 -e -s "original.iso" "build/modded.iso" my-mod.xdelta    # make the patch
xdelta3 -d -s "original.iso" my-mod.xdelta my-modded.iso         # apply it
```

A patch made against the executable alone (`orig/SLUS_209.98` → `build/SLUS_209.98`) is much
smaller when your mod only changes code.

## Testing

Modded discs are checked structurally by the tools (`python3 tools/iso.py check <image>`).
Test them in an emulator such as [PCSX2](https://pcsx2.net) before sharing.
