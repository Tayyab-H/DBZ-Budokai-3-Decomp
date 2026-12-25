#include "m2c_prelude.h"

s32 FUN_001e9290(void *);
extern u8 *D_00470570;

void FUN_001b9e70(u8 *arg0)
{
  u8 *base = D_00470570;
  u8 *v1;
  s32 x;
  *((f32 *) (arg0 + 0x18A4)) -= 3.0f * ((*((f32 *) (base + 0x88F0))) * (*((f32 *) (arg0 + 0xC9C))));
  if (((*((s16 *) (base + 0x8944))) == 0) && ((*((s8 *) (base + 0x8AB2))) == 0))
  {
    x = *(s16 *)(arg0+0x13A4); v1 = arg0 + 0x1360;
    if ((0 - 1) < x)
    {
      if ((*((s32 *) (v1 + 0x48))) == 1) *((f32 *) (arg0 + 0x18A4)) -= 3.0f;
      if ((*((s32 *) (v1 + 0x4C))) == 1) *((f32 *) (arg0 + 0x18A4)) -= 3.0f;
      if ((*((s32 *) (v1 + 0x50))) == 1) *((f32 *) (arg0 + 0x18A4)) -= 3.0f;
      if ((*((s32 *) (v1 + 0x54))) == 1) *((f32 *) (arg0 + 0x18A4)) -= 3.0f;
      {
        u32 offset = (u32)(*(s32 *)(v1+0x58)*4); u32 address = offset + (u32)v1; u8 *p = (u8 *)address;
        if ((*((s16 *) (p + 0x64))) != 0) {
          x = *((s16 *) (p + 0x66));
          if (x < 0) x = -x;
          if (x == 1) *((f32 *) (arg0 + 0x18A4)) -= 3.5f;
        }
      }
      {
        u32 offset = (u32)(*(s32 *)(v1+0x5C)*4); u32 address = offset + (u32)v1; u8 *p = (u8 *)address;
        if ((*((s16 *) (p + 0x64))) != 0) {
          x = *((s16 *) (p + 0x66));
          if (x < 0) x = -x;
          if (x == 1) *((f32 *) (arg0 + 0x18A4)) -= 3.5f;
        }
      }
    }
    else {
      x = FUN_001e9290(arg0);
      *((f32 *) (arg0 + 0x18A4)) -= (f32) x;
    }
  }
  if ((*((f32 *) (arg0 + 0x18A4))) < 0.0f) *((f32 *) (arg0 + 0x18A4)) = 0.0f;
}
