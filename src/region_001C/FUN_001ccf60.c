#include "m2c_prelude.h"

void FUN_001a8770(s32, f32 *);

s32 FUN_001ccf60(void *arg0, void *arg1)
{
  f32 buf[6];
  f32 *src = *(f32 **)((s8 *)arg1 + 0x2C);
  f32 a = src[0], b = src[1], c = src[2], d = src[3], e = src[4];
  buf[0] = e;
  buf[3] = 1.0f;
  buf[1] = d;
  buf[2] = c;
  buf[4] = b;
  buf[5] = a;
  FUN_001a8770(2, buf);
  return 1;
}
