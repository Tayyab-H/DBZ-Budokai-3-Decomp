#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } V4;
typedef struct { f32 a; f32 b; s32 c; s32 d; s32 e; } Obj;
s32 FUN_002a0bc0(s32, s32, s32, V4 *);

s32 FUN_002a46c0(void *arg0, void *arg1)
{
  V4 v;
  Obj *o = *(Obj **)((s8 *)arg1 + 0x2C);
  s32 e = o->e;
  f32 a = o->a;
  s32 d = o->d;
  f32 b = o->b;
  s32 c = o->c;
  v.x = b;
  v.z = 1.0f;
  v.y = a;
  v.w = 1.0f;
  FUN_002a0bc0(e, d, c, &v);
  return 1;
}
