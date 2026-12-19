#include "m2c_prelude.h"

extern void *D_0058D4F0[3];

s32 FUN_0025af70(void *arg0, void *arg1)
{
  f32 new_var3;
  f32 new_var2;
  s8 *new_var;
  void *src;
  void *dst;
  f32 x;
  f32 y;
  f32 z;
  f32 w;
  src = *((void **) (((s8 *) arg1) + 0x2C));
  dst = D_0058D4F0[0];
  new_var3 = *((f32 *) (((s8 *) src) + 0));
  x = *((f32 *) (((s8 *) src) + 4));
  y = *((f32 *) (((s8 *) src) + 8));
  new_var2 = new_var3;
  z = *((f32 *) (((s8 *) src) + 0xC));
  new_var = (s8 *) dst;
  w = new_var2;
  if (dst != 0)
  {
    *((f32 *) (new_var + 0x50)) = z;
    *((f32 *) (((s8 *) dst) + 0x54)) = x;
    *((f32 *) (((s8 *) dst) + 0x58)) = y;
    *((f32 *) (new_var + 0x5C)) = w;
  }
  return 1;
}

