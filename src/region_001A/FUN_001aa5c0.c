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
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef BATTLE_BATTLE_H
#define BATTLE_BATTLE_H
typedef struct Fighter {
      u8 unk0000[0x1350];
      s32 unk1350;                         
      struct Fighter *other;               
      u8 unk1358[0x1360 - 0x1358];
      u8 unk1360[0x13A4 - 0x1360];       
      s16 unk13A4;
      u8 unk13A6[0x17E4 - 0x13A6];
      f32 unk17E4;
      f32 unk17E8;
      u8 unk17EC[0x1AC4 - 0x17EC];
      s32 unk1AC4;
      u8 unk1AC8[0x1ACE - 0x1AC8];
      s16 unk1ACE;
      u8 unk1AD0[0x1AD6 - 0x1AD0];
      s16 unk1AD6;
      f32 unk1AD8;
      f32 unk1ADC;
      u8 unk1AE0[0x1CFC - 0x1AE0];
      s32 unk1CFC;
      u8 unk1D00[0x1EE8 - 0x1D00];
      s32 unk1EE8;
      u8 unk1EEC[0x1FF8 - 0x1EEC];
      s8 unk1FF8;
} Fighter;
typedef struct BattleWork {
      u8 unk0000[0x88EC];
      s32 unk88EC;
      f32 unk88F0;
      u8 unk88F4[0x891C - 0x88F4];
      s32 unk891C;
      u8 unk8920[0x8934 - 0x8920];
      Fighter *fighter[2];
      u8 unk893C[0x8944 - 0x893C];
      s16 unk8944;
      u8 unk8946[0x8952 - 0x8946];
      s16 unk8952;
      u8 unk8954[0x8AB1 - 0x8954];
      s8 unk8AB1;
      s8 unk8AB2;
      s8 unk8AB3;
} BattleWork;
extern BattleWork *D_00470570;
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
extern u8 D_00492FF0[];
static inline void BtlCmd_Fold(s32 *cur, s32 v) {
    if (v <= 0) {
        *cur = (v < *cur) ? *cur : v;
    } else {
        if (*cur <= 0) {
            *cur = v;
        } else {
            *cur = (*cur < v) ? *cur : v;
        }
    }
}
void FUN_001aa5c0(BtlRank *a0) {
    s8 *fl;
    s32 idx;
    s32 t0;
    s32 a3;
    s32 v;
    idx = a0->idx;
    if (idx >= 0) {
        fl = (s8 *)D_00470570 + idx * 8 + 0x88B0;
        a0->f48 = 0x80000000;
        a0->f4C = 0x80000000;
        a0->f50 = 0x80000000;
        a0->f54 = 0x80000000;
        for (t0 = 0; t0 < 2; t0++) {
            for (a3 = 0; a3 < 8; a3++) {
                if (t0 == 0) {
                    v = *(s32 *)(D_00492FC0 + a0->idx * 184 + a3 * 4 + 0x48);
                } else {
                    v = *(s32 *)(D_00492FC0 + a0->idx * 184 + a3 * 4 + 0x94);
                }
                if ((fl[a3] & 1) != 0) {
                    BtlCmd_Fold(&a0->f48, v);
                }
                if ((fl[a3] & 2) != 0) {
                    BtlCmd_Fold(&a0->f4C, v);
                }
                if ((fl[a3] & 4) != 0) {
                    BtlCmd_Fold(&a0->f50, v);
                }
                if ((fl[a3] & 8) != 0) {
                    BtlCmd_Fold(&a0->f54, v);
                }
            }
        }
        BtlCmd_Fold(&a0->f50, *(s32 *)(D_00492FF0 + a0->idx * 184));
    }
}
