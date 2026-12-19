#include "m2c_prelude.h"

typedef struct { f32 x, y, z; s32 c; s32 d; } S;
void FUN_0020e620(s32, const f32 *, s32);

s32 FUN_0025dc50(void *arg0, void *arg1)
{
  S *p = *(S **)((s8 *)arg1 + 0x2C);
  f32 v[4];
  s32 d = p->d;
  f32 y = p->y;
  s32 c = p->c;
  f32 x = p->x;
  v[0] = p->z;
  v[3] = 1.0f;
  v[1] = y;
  v[2] = x;
  FUN_0020e620(d, v, c);
  return 1;
}
