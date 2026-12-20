/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/skill_cmd.c;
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
extern u8 *D_0046FDFC;
extern s32 FUN_0021c2a0(s32);
extern void set_resource_translation_context(s32, s32);
extern void func_0022C560(s32);
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00470238;
extern s32 update_render_state_token_pair(s32, s32);
extern void func_002569E0(s32 *);
void FUN_00256bf0(s32 *a0) {
    s32 *s1 = a0 + 12;
    s32 *s0 = (s32 *)a0[12];
    u8 *g = (u8 *)D_0046FDFC;
    s32 v;
    s32 i;
    s32 *s2;
    s32 j;

    if (FUN_0021c2a0(0x80000000) == 0 || *(s8 *)((u8 *)D_00470570 + 0x8975) != 0) {
        return;
    }
    {
        s32 x = *(s32 *)(g + 0xE60);

        D_00470704 = x;
        D_0047070C = 0x4000000;
        D_00470708 = 0;
        set_resource_translation_context(x, 0x4000000);
        D_00470238 = 0;
    }
    func_0022C560(s1[1]);
    if (s0[1] == 2) {
        for (i = 0, s2 = s1; i < 2; i++, s2 += 1) {
            if (s2[3] != 0) {
                func_0022C560(s2[3]);
            }
            v = update_render_state_token_pair(2, 0x335AB);
            if (s2[7] != 0) {
                func_0022C560(s2[7]);
            }
            update_render_state_token_pair(2, v);
        }
        func_0022C560(s1[2]);
        func_002569E0(s0);
        if (s1[9] != 0) {
            func_0022C560(s1[9]);
        }
    }
    for (j = 0; j < 2; j++, s1 += 1) {
        if (s1[11] != 0) {
            func_0022C560(s1[11]);
        }
    }
}
