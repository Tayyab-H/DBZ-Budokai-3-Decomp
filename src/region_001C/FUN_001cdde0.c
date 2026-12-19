#include "m2c_prelude.h"

extern u8 **D_00470570;

s32 FUN_001cdde0(void *arg0, u8 *arg1)
{
  s32 *p = *(s32 **)(arg1 + 0x2C);
  s32 idx = p[0];
  u8 *obj = D_00470570[p[1] + 0x224D];
  if (idx >= 0 && idx < 0x16)
  {
    *(f32 *)(arg1 + 0x40) = ((f32 *)(obj + 0x658))[idx * 4];
  }
  else
  {
    *(f32 *)(arg1 + 0x40) = *(f32 *)(obj + 0x48);
  }
  return 1;
}
