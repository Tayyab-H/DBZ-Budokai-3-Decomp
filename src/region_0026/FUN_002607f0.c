#include "m2c_prelude.h"

void FUN_00209b50(s32 a, f32 *b, s32 c);
extern s32 D_0047079C;
extern s32 D_0058EE50[];

typedef struct { f32 x, y, z; s32 idx; } Obj;

s32 FUN_002607f0(void *arg0, u8 *arg1)
{
  f32 v[4];
  Obj *o = *((Obj **) (arg1 + 0x2C));
  f32 z = o->z;
  f32 y = o->y;
  f32 x = o->x;
  s32 h = D_0058EE50[o->idx];
  if (D_0047079C != 0)
  {
    return 1;
  }
  if (h != 0)
  {
    v[0] = z;
    v[1] = y;
    v[2] = x;
    v[3] = 1.0f;
    FUN_00209b50(h, v, 0);
  }
  return 1;
}

