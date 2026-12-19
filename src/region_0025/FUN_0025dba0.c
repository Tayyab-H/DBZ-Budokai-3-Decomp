#include "m2c_prelude.h"

void FUN_0020e290(s32, f32 *, s32);

s32 FUN_0025dba0(void *arg0, void *arg1)
{
  f32 v[4];
  f32 *p = *(f32 **)((s8 *)arg1 + 0x2C);
  s32 a = *(s32 *)((s8 *)p + 0x10);
  f32 y = p[1];
  s32 c = *(s32 *)((s8 *)p + 0xC);
  f32 x = p[0];
  f32 z = p[2];
  v[0] = z;
  v[1] = y;
  v[2] = x;
  v[3] = 1.0f;
  v[2] = 1.0f;
  FUN_0020e290(a, v, c);
  return 1;
}
