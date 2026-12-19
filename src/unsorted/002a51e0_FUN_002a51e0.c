#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec;
void FUN_002a21f0(f32 *, f32);
s32 FUN_002a5030(u8 *, u8 *);
extern s32 D_004700B0;
extern f32 D_004708DC;

s32 FUN_002a51e0(u8 *arg0, u8 *arg1)
{
  f32 *src = *((f32 **) (((s8 *) arg1) + 0x2C));
  f32 a, b, x, y, z, f;
  a = src[6];
  b = src[5];
  x = src[4];
  y = src[3];
  z = src[2];
  f = src[0];
  {
    f32 vec[4] = {0};
  *((volatile f32 *) (&vec[0])) = x;
  vec[1] = y;
  vec[2] = z;
  vec[3] = 0;
  D_004708DC = a;
  if (!(b < 0.0f))
  {
    D_004708DC += b;
  }
  D_004700B0 = 1;
  FUN_002a21f0(vec, f);
  }
  *(s32 (**)(u8 *, u8 *))(arg0 + 0x10) = FUN_002a5030;
  return FUN_002a5030(arg0, arg1);
}
