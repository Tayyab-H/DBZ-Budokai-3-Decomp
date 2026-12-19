#include "m2c_prelude.h"

void dispatch_character_light_scene_callback(s32, s32, void *);
void memset_001258f8(void *, s32, s32);

typedef struct { s32 a; s32 pad[3]; f32 v[4]; s32 rest[4]; } S;

s32 FUN_001ccbf0(void *arg0, void *arg1)
{
  S s;
  f32 *p = *(f32 **)((s8 *)arg1 + 0x2C);
  f32 x = p[0];
  f32 y = p[1];
  f32 z = p[2];
  memset_001258f8(&s, 0, 0x30);
  s.a = 0;
  {
  f32 *q = s.v;
  q[0] = z;
  q[1] = y;
  q[2] = x;
  *(s32 *)&q[3] = 0x3F800000;
  }
  dispatch_character_light_scene_callback(0, 0, &s);
  return 1;
}
