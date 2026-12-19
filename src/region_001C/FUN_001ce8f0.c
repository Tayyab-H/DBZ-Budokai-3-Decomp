#include "m2c_prelude.h"

extern f32 D_004B4220[];
extern f32 D_004B4224[];
extern f32 D_004B4228[];
extern s32 D_004B422C[];
extern s32 D_004B4230[];
extern f32 D_004B4234[];
extern f32 D_004B4238[];
extern f32 D_004B423C[];

s32 FUN_001ce8f0(void *arg0, void *arg1)
{
  void *p;
  f32 a, b, c, d, e, f;
  s32 v;
  p = *((void **) (((s8 *) arg1) + 0x2C));
  a = *((f32 *) (((s8 *) p) + 0));
  b = *((f32 *) (((s8 *) p) + 4));
  c = *((f32 *) (((s8 *) p) + 8));
  d = *((f32 *) (((s8 *) p) + 12));
  e = *((f32 *) (((s8 *) p) + 16));
  f = *((f32 *) (((s8 *) p) + 20));
  v = *((s32 *) (((s8 *) p) + 24));
  D_004B4230[0] = v;
  D_004B4234[0] = c;
  D_004B4220[0] = f;
  D_004B4224[0] = e;
  D_004B4228[0] = d;
  D_004B422C[0] = 0x3F800000;
  D_004B4238[0] = b;
  D_004B423C[0] = a;
  return 1;
}
