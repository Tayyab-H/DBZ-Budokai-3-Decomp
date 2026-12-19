#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cd800(void *arg1)
{
  void *p;
  f32 v = ((f32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (((*(*((s32 **) (((s8 *) p) + 0x2C)))) << 2) + D_00470570)) + 0x8934)))) + 0x17A4)))) / 65536.0f;
  *((f32 *) (((s8 *) p) + 0x40)) = (f32) (360.0f * v);
  p = arg1;
  return 1;
}

