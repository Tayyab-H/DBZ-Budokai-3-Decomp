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
typedef struct MotEntry {
      s32 data;
      s32 unk04[3];
} MotEntry;
typedef struct MotKey {
      s16 time;
      s8 value;
      s8 unk03;
} MotKey;
typedef struct MotTrack {
      s32 unk00;
      s32 numKeys;
      s32 unk08;
      MotKey *keys;
} MotTrack;
typedef struct MotFile {
      u8 unk00[0x10];
      s32 count;
      MotEntry *entries;
      MotTrack *tracks;
      void *unk1C;
} MotFile;
extern void func_00125740(void *, void *, s32);
void FUN_001a84b0(void *a0x) {
    u8 *e;
    u8 *p;
    u8 *w;
    u8 *cur;

    p = (u8 *)a0x;
    w = (u8 *)D_00470570;
    e = w + 0xA0;
    if (*(s32 *)(p + 0x20) == 0) {
        *(f32 *)(e + 0x130) = 1.0f;
        if (*(s32 *)(p + 0x30) & 1) {
            *(f32 *)(e + 0x138) = 0.0f;
            *(f32 *)(e + 0x140) = 0.0f;
        } else {
            if (*(u8 **)(w + 0x260) != e + 0xF0) {
                func_00125740(e + 0xF0, e + 0xB0, 0x40);
                *(f32 *)(e + 0x138) = 1.0f;
            }
            *(f32 *)(e + 0x140) = 1.0f;
        }
        *(u8 **)(w + 0x260) = e + 0xF0;
    } else if (*(s32 *)(p + 0x20) == 1) {
        if (*(s32 *)(p + 0x24) != 7) {
            if (*(s32 *)(p + 0x30) & 2) {
                if (*(u8 **)(w + 0x260) != e + 0xB0) {
                    func_00125740(e + 0xB0, e + 0xF0, 0x40);
                }
                *(f32 *)(e + 0x13C) = 1.0f;
            } else {
                *(f32 *)(e + 0x13C) = 0.0f;
            }
            *(f32 *)(e + 0x130) = 1.0f;
        } else {
            *(f32 *)(e + 0x13C) = *(f32 *)(p + 0x3C);
            *(f32 *)(e + 0x130) = *(f32 *)(p + 0x44);
            *(f32 *)(p + 0x40) = (f32)(*(MotFile **)(p + 0x34))->entries[*(s32 *)(p + 0x38)].unk04[1] - 1.0f;
        }
        *(u8 **)(w + 0x260) = e + 0xB0;
    }
    cur = *(u8 **)(w + 0x260);
    *(s32 *)(cur + 0x30) = 0;
    *(s32 *)(cur + 0x38) = *(s32 *)(cur + 0x38) | 1;
    func_00125740(e + 0x160, p, 0x50);
}
