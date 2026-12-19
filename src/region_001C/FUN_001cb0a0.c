#include "m2c_prelude.h"
typedef struct { f32 x, y, z, w; } V4;
typedef struct { f32 v[6]; } P6;
typedef struct { u8 pad[0x2C]; P6 *p; u8 pad2[0x10]; f32 d; } Obj;

f32 distance_between_xyz_points(V4 *a, V4 *b);

s32 FUN_001cb0a0(s32 arg0, Obj *arg1)
{
  V4 a;
  V4 b;
  P6 *p = arg1->p;
  f32 f5 = p->v[0], f4 = p->v[1], f3 = p->v[2], f2 = p->v[3], f1 = p->v[4], f0 = p->v[5];
  a.x = f0;
  a.w = 1.0f;
  a.y = f1;
  b.w = 1.0f;
  a.z = f2;
  b.x = f3;
  b.y = f4;
  b.z = f5;
  arg1->d = distance_between_xyz_points(&a, &b);
  return 1;
}
