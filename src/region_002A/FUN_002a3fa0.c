#include "m2c_prelude.h"

M2C_UNK FUN_002a07a0();

s32 FUN_002a3fa0(void *arg0, void *arg1)
{
  f32 v[4];
  f32 *p = *(f32 **)((s8 *)arg1 + 0x2C);
  s32 a = *(s32 *)((s8 *)p + 0x10);
  f32 y = p[1];
  s32 b = *(s32 *)((s8 *)p + 0xC);
  f32 x = p[0];
  v[0] = p[2];
  v[3] = 1.0f;
  v[1] = y;
  v[2] = x;
  FUN_002a07a0(a, b, v);
  return 1;
}
