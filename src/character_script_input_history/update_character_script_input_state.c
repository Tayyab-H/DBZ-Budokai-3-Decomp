/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/btl_cmd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef BATTLE_BATTLE_H
#define BATTLE_BATTLE_H
#endif
typedef struct BtlRank {
      u8 unk00[0x44];
      s16 idx;
      u8 unk46[0x48 - 0x46];
      s32 f48;
      s32 f4C;
      s32 f50;
      s32 f54;
      u8 unk58[0x42C - 0x58];
      s16 cnt[4];
      s16 hist[4];
      s8 hpos;
      s8 state;
} BtlRank;
extern u8 D_00492FC0[];
void update_character_script_input_state(BtlRank *a0) {
    s32 p;
    s32 j;
    s32 i;
    s32 x;

    for (p = 0; p < 2; p++) {
        for (j = 0; j < 4; j++) {
            if (p == 0) {
                x = *(s32 *)(D_00492FC0 + a0->idx * 184 + j * 4 + 0x38);
            } else {
                x = *(s32 *)(D_00492FC0 + a0->idx * 184 + j * 4 + 0x84);
            }
            if (x <= 0) {
                a0->cnt[j] = (x < a0->cnt[j]) ? a0->cnt[j] : x;
            } else {
                if (a0->cnt[j] <= 0) {
                    a0->cnt[j] = x;
                } else {
                    a0->cnt[j] = (a0->cnt[j] < x) ? a0->cnt[j] : x;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (a0->cnt[i] == 1) {
            if (i != a0->hist[a0->hpos]) {
                a0->hpos = (a0->hpos + 1) % 3;
                a0->hist[a0->hpos] = i;
                if (a0->state < 4) {
                    a0->state++;
                }
            }
        }
    }
}
