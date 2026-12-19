#include "m2c_prelude.h"

void FUN_0029e120(s32, s32, s32, float, float);
void FUN_0029e610(s32);
s32 FUN_0029e7f0(s32);
extern s8 D_00511450[];
extern s32 D_005AB7F0[];

s32 FUN_002a2bb0(void *arg0)
{
  s32 p;
  s32 v;
  s32 c = D_00511450[0];
  if (c < 0x16) {
    v = c;
  } else if (c < 0x1A) {
    v = c + 5;
  } else {
    v = c + 6;
  }
  p = D_005AB7F0[0];
  if (FUN_0029e7f0(p) == 0)
    return 3;
  *(s32 *)((s8 *)arg0 + 0x10) = 0;
  FUN_0029e610(p);
  FUN_0029e120(p, v, 1, 1.0f, 0.0f);
  return 1;
}
