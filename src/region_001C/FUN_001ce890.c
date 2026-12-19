#include "m2c_prelude.h"

extern f32 D_004B4220[];
extern f32 D_004B4224[];
extern f32 D_004B4228[];
extern s32 D_004B422C[];
extern s32 D_004B4230[];
extern f32 D_004B4234[];

s32 FUN_001ce890(void *arg0, void *arg1)
{
  void *p;
  f32 x, y, z, w;
  s32 v;
  p = *((void **)((s8 *)arg1 + 0x2C));
  x = *(f32 *)((s8 *)p + 0);
  y = *(f32 *)((s8 *)p + 4);
  z = *(f32 *)((s8 *)p + 8);
  w = *(f32 *)((s8 *)p + 12);
  v = *(s32 *)((s8 *)p + 16);
  D_004B4230[0] = v;
  D_004B4234[0] = x;
  D_004B4220[0] = w;
  D_004B4224[0] = z;
  D_004B4228[0] = y;
  D_004B422C[0] = 0x3F800000;
  return 1;
}
