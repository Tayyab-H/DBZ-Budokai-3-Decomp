#include "m2c_prelude.h"

extern u8 D_005BC9E0[];

typedef struct {
  s32 pad0;
  u8 *p4;
  s32 i8;
  s32 padc[2];
  s32 flags;
  u8 pad18[0x50 - 0x18];
  f32 w50, h54;
  u8 pad58[8];
  f32 x60, y64;
  u8 pad68[8];
  f32 x70, y74;
  u8 pad78[8];
  f32 c80, c84;
} Obj;

s32 FUN_002aac30(s32 **arg0, u8 *arg1)
{
  f32 *v = *(f32 **)(arg1 + 0x2C);
  Obj *o = (Obj *)(D_005BC9E0 + **arg0 * 0x1A0 + ((s32 *)v)[2] * 0xD0);
  u8 *a1 = o->p4;
  u8 *a0 = a1 + *(s32 *)(a1 + *(s32 *)(a1 + 0x14) + o->i8 * 4);
  f32 h;
  o->w50 = (f32)*(s16 *)(a0 + 0x10) * v[1];
  o->h54 = (f32)*(s16 *)(a0 + 0x12) * v[0];
  if (o->flags & 1) {
    h = 0.5f * o->w50;
    o->x60 = o->c80 - h;
    o->x70 = o->c80 + h;
  } else {
    o->x70 = o->x60 + o->w50;
  }
  if (o->flags & 2) {
    h = 0.5f * o->h54;
    o->y64 = o->c84 - h;
    o->y74 = o->c84 + h;
  } else {
    o->y74 = o->y64 + o->h54;
  }
  return 1;
}
