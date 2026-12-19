#include "m2c_prelude.h"

void FUN_00208f70(s32);
void FUN_00240a90();
extern u8 D_004505F0[];
extern u8 *D_0046FE44;

void FUN_00240e40(int arg0)
{
  f32 f;
  u8 *a2;
  u8 *a1;
  FUN_00240a90();
  a2 = D_0046FE44 + arg0 * 128;
  a1 = D_004505F0 + arg0 * 0xC0;
  if (*(s8 *)(a2 + 0x3D) != -1)
  {
    f = *(f32 *)(a2 + 0x24);
    if (!(f < 0.0f))
      *(f32 *)(a1 + 0x60) = 0.2f * f;
    else
      *(f32 *)(a1 + 0x60) = 0.0f;
    FUN_00208f70(*(s32 *)(a2 + 0x48));
  }
}
