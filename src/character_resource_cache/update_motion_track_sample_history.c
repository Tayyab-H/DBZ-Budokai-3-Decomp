/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_body.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef BATTLE_CHARACTER_H
#define BATTLE_CHARACTER_H
#endif
typedef struct BodyAnim {
      u8 unk00[0x6C];
      s8 unk6C;
      s8 unk6D;
      s8 unk6E;
      s8 unk6F;
} BodyAnim;
void update_motion_track_sample_history(BodyAnim *b, s32 x, s32 y) {
    if (b != 0) {
        x = (x == -1) ? b->unk6D : x;
        b->unk6C = b->unk6D;
        b->unk6E = b->unk6F;
        b->unk6D = x;
        b->unk6F = y;
    }
}
