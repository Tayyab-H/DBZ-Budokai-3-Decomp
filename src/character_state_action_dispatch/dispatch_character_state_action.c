/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/btl_main.c;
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
#endif
#ifndef BATTLE_STAGE_H
#define BATTLE_STAGE_H
#endif
#define FT_FIELD(ft, type, off) (*(type *)((u8 *)(ft) + (off)))
extern void func_002CBFF0(s32, void *);
extern void (*D_00468460[])(void *);
extern s32 (*D_00468240[])(void *);
#if 0
extern void func_001A37D0(s32, s32);
extern void func_001A36E0(s32, s32);
#endif
#define AFAB0_LEAF(x) do { func_001A37D0((x), p[2]); func_001A36E0((x), p[3]); } while (0)
#undef AFAB0_LEAF
#ifndef BATTLE_CHARACTER_H
#define BATTLE_CHARACTER_H
#endif
extern void func_001C0130(Fighter *f, s32 a);
typedef s32 (*CollFunc)(s32, s32, s32);
void dispatch_character_state_action(Fighter *f, s32 mode) {
    switch (mode) {
    case 0x14:
        func_001C0130(f, 0);
        return;
    case 0:
    case 1:
        FT_FIELD(f, s16, 0xCB4) = 0;
        break;
    }
    FT_FIELD(f, s8, 0x2004) = 1;
    FT_FIELD(f, s8, 0x1FFB) = 1;
    if (mode != 0xF) {
        FT_FIELD(f, s16, 0xCB6) = 0;
    }
    FT_FIELD(f, s8, 0x2006) = 0;
    ((void (*)(Fighter *))D_00468460[mode])(f);
    func_002CBFF0(1, f);
}
