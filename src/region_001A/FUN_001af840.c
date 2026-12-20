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
#ifndef BATTLE_STAGE_H
#define BATTLE_STAGE_H
#endif
extern void func_001CA460(s32, s32);
extern void *register_tcb(void (*update)(void *), void *, s32, s32, s32, char *);
void FUN_001af840(void *);
extern s8 D_004B4B40[];
extern s32 (*D_00468240[])(void *);
extern void retire_tcb_record(void *);
extern char D_00468390[];
void FUN_001b0440(Fighter *f);
void FUN_001af840(void *f) {
    s32 *q;
    u8 *bw;
    s32 (**pf)(void *);
    s32 (*fn)(void *);
    s32 ret;

    q = (s32 *)((u8 *)f + 0x30);
    switch (*D_004B4B40) {
    default:
        return;
    case 3:
    case 9:
    case 0xF:
    case 0x12:
    case 0x14:
    case 0x15:
    case 0x19:
        *q = *q - 1;
        if (*q < 0) {
            func_001CA460(2, 0);
            bw = (u8 *)D_00470570;
            pf = D_00468240;
            fn = *pf;
            while (fn != NULL) {
                ret = fn(bw + 0x690);
                if (ret != 0) {
                    *(s32 *)(bw + 0x8970) = ret;
                }
                pf++;
                fn = *pf;
            }
            retire_tcb_record(f);
            register_tcb((void (*)(void *))FUN_001b0440, 0, 0x4000, 0x20, (s32)0x80000000, D_00468390);
        }
        break;
    }
}
#undef AFAB0_LEAF
