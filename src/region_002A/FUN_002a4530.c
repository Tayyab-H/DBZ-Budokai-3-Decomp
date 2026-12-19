#include "m2c_prelude.h"

typedef struct { f32 x, y, z; s32 a; s32 b; } S;
typedef struct { u8 pad[0x2C]; S *s; } O;

void FUN_002a0ad0(s32, s32, f32 *);

s32 FUN_002a4530(void *arg0, O *arg1)
{
  f32 v[4];
  S *s = arg1->s;
  s32 b = s->b;
  f32 y = s->y;
  s32 a = s->a;
  f32 x = s->x;
  v[0] = s->z;
  *(s32 *)&v[3] = 0x3F800000;
  v[1] = y;
  v[2] = x;
  FUN_002a0ad0(b, a, v);
  return 1;
}
