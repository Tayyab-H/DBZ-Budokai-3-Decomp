#include "m2c_prelude.h"

typedef struct {
  u8 pad0[0x14];
  s32 flags;
  u8 pad18[0x38];
  f32 w;
  f32 h;
  u8 pad58[8];
  f32 x0;
  f32 y0;
  u8 pad68[8];
  f32 x1;
  f32 y1;
  u8 pad78[8];
  f32 cx;
  f32 cy;
} Ent;

typedef struct { f32 h; f32 w; s32 idx; } Src;

extern u8 D_005BC9E0[];

s32 FUN_002ab2e0(s32 **arg0, u8 *arg1)
{
  Src *s = *(Src **)(arg1 + 0x2C);
  Ent *e = (Ent *)(s->idx * 0xD0 + (D_005BC9E0 + **arg0 * 0x1A0));
  f32 t;
  e->w = s->w;
  e->h = s->h;
  if (e->flags & 1) {
    t = 0.5f * e->w;
    e->x0 = e->cx - t;
    e->x1 = e->cx + t;
  } else {
    e->x1 = e->x0 + e->w;
  }
  if (e->flags & 2) {
    t = 0.5f * e->h;
    e->y0 = e->cy - t;
    e->y1 = e->cy + t;
  } else {
    e->y1 = e->y0 + e->h;
  }
  return 1;
}
