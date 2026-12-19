#include "m2c_prelude.h"

void FUN_0020eb70(s32, f32 *);

s32 FUN_0025e350(void *arg0, void *arg1)
{
  f32 v[4];
  f32 *p = *(f32 **)((s8 *)arg1 + 0x2C);
  s32 a = *(s32 *)(p + 3);
  f32 y = p[1], x = p[0], z = p[2];
  v[0] = z;
  v[1] = y;
  v[2] = x;
  v[3] = 1.0f;
  FUN_0020eb70(a, v);
  return 1;
}
