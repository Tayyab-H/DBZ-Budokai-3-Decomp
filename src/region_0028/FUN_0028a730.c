#include "m2c_prelude.h"
void FUN_00143d60(s32,s32,s32,s32);
void FUN_00143f20(s32,s32,f32);
void FUN_001ef510(u8 *,s32);
void FUN_001ef730(u8 *);
void FUN_001ef930(u8 *,u8 *);
void FUN_002880b0(s32);
void FUN_00288870(s32);
extern void D_0028DDA0(),D_0028DDB0(),D_0028DDF0();
extern s32 D_00470850,D_00470854,D_00470858;
extern u8 *D_00470870;
extern u8 *D_0047088C;
extern M2C_UNK *D_00470894;
extern u16 D_00492FCE[],D_00492FD2[],D_00493032[],D_00493086[],D_0049308A[],D_004930EA[];
extern M2C_UNK D_004B4B40[];
extern s8 D_004B4B64[];
extern s32 D_004B4BE0[];
extern f32 D_004E0614[];
extern void FUN_0028a9e0();
static inline void set_cb(u8 *obj, void (*p)()) { void (*q)(); if (p == 0) q = 0; else q = p; *(void (**)())(obj + 0x1c) = q; }
void FUN_0028a730(u8 *arg0)
{
  s32 keys;
  void (*cb)();
  FUN_002880b0(D_00470854);
  keys = (*D_00492FCE) | (*D_00493086);
  if (keys & 0x1000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    D_00470858 = 2;
    FUN_00288870(-1);
    set_cb(D_0047088C, D_0028DDB0);
    D_00470894 = D_0028DDA0;
    return;
  }
  if (keys & 0x4000)
  {
    if (D_00470854 != 0)
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 5, 0);
      }
      D_00470858 = 2;
      FUN_00288870(-1);
      set_cb(D_0047088C, D_0028DDB0);
      D_00470894 = D_0028DDA0;
    }
    else
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 3, 0);
      }
      FUN_001ef510(D_00470870, 0xd680);
      FUN_001ef930((u8 *)D_004B4B40, D_00470870);
      FUN_001ef730(D_00470870);
      *D_004B4BE0 = 0;
      *D_004B4B64 = -1;
      FUN_00288870(3);
      set_cb(arg0, D_0028DDF0);
      D_00470894 = (M2C_UNK *) FUN_0028a9e0;
      D_00470850 = 0x78;
    }
  }
  keys = (((*D_00492FD2) | (*D_00493032)) | ((*D_0049308A) | (*D_004930EA))) & 0x50;
  switch (keys) {
  case 0x10:
  case 0x40:
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 2, 0);
    }
    D_00470854 ^= 1;
    break;
  default: return;
  }
}

