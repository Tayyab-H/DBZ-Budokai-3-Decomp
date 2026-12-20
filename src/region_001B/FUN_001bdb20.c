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
typedef unsigned short u16;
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
#define BW_FIELD(bw, type, off) (*(type *)((u8 *)(bw) + (off)))
#endif
extern void advance_character_frame_state_with_unit_scale(void *, s32);
extern void func_002CBFF0(s32, void *);
extern void func_001E5040(void *);
extern void (*D_00468460[])(void *);
extern s32 func_001C2B10(void *);
extern s32 func_001E94C0(void *);
void func_001ABD30(Fighter *f);
extern void func_001E3200(void *a);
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
extern void func_001E3200(void *);
void FUN_001bdb20(u8 *arg0)
{
  u8 *new_var;
  s32 r;
  f32 k;
  u8 *q;
  r = -1;
  new_var = arg0;
  k = BW_FIELD(D_00470570, f32, 0x88F0) * (*((f32 *) (arg0 + 0xC9C)));
  if ((!((*((u16 *) (arg0 + 0xCB2))) & 0x80)) && ((*((f32 *) (new_var + 0xC60))) <= 10.0f))
  {
    *((u16 *) (new_var + 0xCB2)) = 1;
    if ((*((s8 *) (new_var + 0x2010))) != 0)
    {
      *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x8000);
    }
    if ((*((s8 *) (new_var + 0x2011))) != 0)
    {
      *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x4000);
    }
  }
  else
  {
    func_001ABD30((Fighter *) (new_var + 0x1360));
  }
  advance_character_frame_state_with_unit_scale(new_var, 0);
  if ((*((u16 *) (new_var + 0xCB2))) & 0x80)
  {
    if ((*((s16 *) (new_var + 0x13A4))) > -1)
    {
      r = func_001C2B10(new_var);
      q = new_var + 0x1360;
      if ((((s16 *) (q + 0x64))[(*((s32 *) (q + 0x58))) * 2] >= 0) || (!((*((f32 *) (new_var + 0xCB8))) < (15.0f * k))))
      {
        *((u16 *) (new_var + 0xCB2)) = 0x10;
        if ((*((s8 *) (new_var + 0x2010))) != 0)
        {
          *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x8000);
        }
        if ((*((s8 *) (new_var + 0x2011))) != 0)
        {
          *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x4000);
        }
        *((s8 *) (new_var + 0x1FFD)) = 1;
        func_001E3200(new_var);
      }
    }
    else
    {
      r = func_001E94C0(new_var);
      if ((r != 3) || (!((*((f32 *) (new_var + 0xCB8))) < (15.0f * k))))
      {
        *((u16 *) (new_var + 0xCB2)) = 0x10;
        if ((*((s8 *) (new_var + 0x2010))) != 0)
        {
          *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x8000);
        }
        if ((*((s8 *) (new_var + 0x2011))) != 0)
        {
          *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x4000);
        }
        *((s8 *) (new_var + 0x1FFD)) = 1;
        func_001E3200(new_var);
      }
    }
  }
  if (((*((s32 *) (new_var + 0xC64))) != 0) || (r == 11))
  {
    if (r < 0)
    {
      if ((*((s16 *) (new_var + 0x13A4))) > -1)
      {
        r = func_001C2B10(new_var);
      }
      else
      {
        r = func_001E94C0(new_var);
      }
      if (r == 11)
      {
        r = 3;
      }
    }
    *((s32 *) (new_var + 0x1864)) = 1;
    if ((*((s8 *) (new_var + 0x1FF9))) != 0)
    {
      u8 *p = *((u8 **) (new_var + 0xBB4));
      if ((((*((f32 *) (new_var + 0x44))) - (*((f32 *) (p + 0xC)))) - (*((f32 *) (new_var + 0x1844)))) <= 0.0f)
      {
        *((s8 *) (new_var + 0x1FF9)) = 0;
        *((s32 *) (new_var + 0x1864)) = (*((s32 *) (new_var + 0x1864))) | 8;
      }
    }
    func_001E5040(new_var);
    if (r == 0)
    {
      *((s16 *) (new_var + 0xCB4)) = 1;
    }
    else
    {
      *((s16 *) (new_var + 0xCB4)) = 0;
    }
    *((s8 *) (new_var + 0x2004)) = 1;
    *((s8 *) (new_var + 0x1FFB)) = 1;
    if (r != 0xF)
    {
      *((s16 *) (new_var + 0xCB6)) = 0;
    }
    *((s8 *) (new_var + 0x2006)) = 0;
    D_00468460[r](new_var);
    func_002CBFF0(1, new_var);
  }
}
