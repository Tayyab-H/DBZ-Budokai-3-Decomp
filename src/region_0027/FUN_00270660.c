#include "m2c_prelude.h"

typedef struct {
  u8 pad0[0x24];
  f32 x24;
  u8 pad28[0xC];
  f32 x34;
  u8 pad38[4];
  f32 x3C;
} Rec;

typedef struct {
  u8 pad0[0x38];
  s32 x38;
} Inner;

typedef struct {
  u8 pad0[0x1C];
  Inner *x1C;
} Mid;

typedef struct {
  u8 pad0[0x20];
  Mid *x20;
  u8 pad24[0x28];
  s32 x4C;
  s32 x50;
  u8 pad54[0x5DC - 0x54];
  s32 x5DC[0x30];
  s32 x69C[0x30];
} Ctx;

Rec *acquire_render_record_buffer(s32 a, f32 b);
void enqueue_render_graph_record(Rec *r, s32 a);
void render_record_if_active(Rec *r);
extern f32 D_00470018;
extern Ctx *D_004707FC;

static inline s32 find_prev(Ctx *c, s32 cur)
{
  s32 i;
  for (i = cur - 1; i >= 0; i--) {
    if (c->x5DC[i] >= 0) return i;
  }
  return -1;
}

static inline s32 find_next(Ctx *c, s32 cur)
{
  s32 i;
  for (i = cur + 1; i < 0x30; i++) {
    if (c->x5DC[i] >= 0) return i;
  }
  return -1;
}

static inline s32 get_off(s32 i)
{
  if (i < 0) return -1;
  return D_004707FC->x69C[i] - D_004707FC->x4C;
}

void FUN_00270660(void)
{
  Ctx *c = D_004707FC;
  s32 cur = c->x50;
  s32 i;
  s32 s1;
  s32 s0;
  s32 v;
  Rec *r;

  i = find_prev(c, cur);
  if (i >= 0) {
    s1 = D_004707FC->x69C[i] - D_004707FC->x4C;
  } else {
    s1 = -1;
  }
  i = find_next(c, cur);
  if (i > 0) {
    s0 = D_004707FC->x69C[i] - D_004707FC->x4C;
    if (s0 > 9) s0 = 9;
  } else {
    s0 = 9;
  }
  r = acquire_render_record_buffer(c->x20->x1C->x38, 0.0f);
  if (s1 >= 0) {
    f32 t;
    f32 f = (f32)(s1 + 1);
    t = D_00470018 * f;
    r->x24 = r->x24 + t;
    t = D_00470018 * (f32)(s1 + 1);
    r->x3C = r->x3C - t;
  } else {
    r->x24 = r->x24 + D_00470018;
  }
  if (s0 < 9) {
    if (s1 >= 0) v = s0 - s1; else v = s0;
    r->x3C = (f32)v * D_00470018;
  }
  if (s1 < 0) {
    r->x34 = r->x34 - D_00470018;
  }
  if (s0 == 9) {
    r->x3C = r->x3C + D_00470018;
  }
  render_record_if_active(r);
  enqueue_render_graph_record(r, 1);
}
