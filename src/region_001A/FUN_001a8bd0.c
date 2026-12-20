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
extern s32 func_001A8930(s32, void *, s32);
extern s32 func_001A8E60(s32, void *);
void FUN_001a8bd0(u8 *a0) {
    u8 *s6;
    s32 s5;
    s32 s4;
    s32 s3;
    s32 s2;
    s32 s1;
    s32 s7;
    s32 r;
    s32 a6;
    s32 p;
    f32 f;

    a6 = *(s8 *)(a0 + 0x6);
    s6 = (u8 *)D_00470570 + ((a6 * 257) << 5) + 0x830;
    s5 = 0;
    s7 = 0;
    if (0 < *(s16 *)a0) {
        s3 = 0;
        s2 = 0;
        s1 = 0;
        do {
            *(s16 *)(*(s32 *)(a0 + 0x10) + s3) = -1;
            r = func_001A8930(*(s32 *)(*(s32 *)(a0 + 0x8) + s2), s6, 0);
            *(s16 *)(*(s32 *)(a0 + 0x14) + s3) = (s16)r;
            if (func_001A8E60(*(s32 *)(*(s32 *)(a0 + 0x8) + s2), s6) != 0) {
                s4 = 0;
                if (*(u8 *)(a0 + 0x7) == 0) {
                    if (func_001A8D90((void *)*(s32 *)(*(s32 *)(a0 + 0x8) + s2), s6) != 0) {
                        s4 = 1;
                    }
                } else {
                    f = *(f32 *)(s6 + 0xC58);
                    p = *(s32 *)(*(s32 *)(a0 + 0x8) + s2);
                    if (f <= (f32)*(s16 *)(p + 0x6)) {
                        if (!(f < (f32)*(s16 *)(p + 0x4))) {
                            s4 = 1;
                        }
                    }
                }
                if (s4 != 0) {
                    *(s32 *)(*(s32 *)(a0 + 0xC) + s1) = *(s32 *)(*(s32 *)(a0 + 0x8) + s2);
                    s1 += 4;
                    *(s16 *)(*(s32 *)(a0 + 0x10) + s3) = (s16)s5;
                    s5++;
                }
            }
            s7++;
            s3 += 2;
            s2 += 4;
        } while (s7 < *(s16 *)a0);
    }
    *(s16 *)(a0 + 0x2) = (s16)s5;
}
