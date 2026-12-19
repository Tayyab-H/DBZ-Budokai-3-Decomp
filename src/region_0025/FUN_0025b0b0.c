#include "m2c_prelude.h"

typedef struct { u8 pad[0x34]; s32 s34; u8 pad2[8]; f32 x40; f32 x44; } Obj;
extern Obj *D_0058D4F4[];

s32 FUN_0025b0b0(void *arg0, void *arg1)
{
  s32 *p = *(s32 **)((s8 *)arg1 + 0x2C);
  Obj *o = D_0058D4F4[0];
  s32 a = p[0];
  s32 b = p[1];
  if (o != 0) {
    o->x40 = (f32)b;
    o->x44 = (f32)a;
    o->s34 = 4;
  }
  return 1;
}
