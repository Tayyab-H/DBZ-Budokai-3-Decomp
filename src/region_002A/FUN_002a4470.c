#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { f32 a, b, c; s32 d; s32 e; } Obj;

s32 FUN_002a09f0(s32, s32, Vec4 *);

s32 FUN_002a4470(void *arg0, void *arg1)
{
  Vec4 v;
  Obj *o = *(Obj **)((s8 *)arg1 + 0x2C);
  s32 e = o->e;
  f32 b = o->b;
  s32 d = o->d;
  f32 a = o->a;
  v.x = o->c;
  v.w = 1.0f;
  v.y = b;
  v.z = a;
  FUN_002a09f0(e, d, &v);
  return 1;
}
