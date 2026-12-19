#include "m2c_prelude.h"

typedef struct {
  s8 pad0;
  s8 b1;
  s8 b2;
} Info;

typedef struct {
  u8 pad0[0x10];
  s16 w;
  s16 h;
} Dim;

typedef struct {
  u8 pad0[0x1C];
  s32 *nodes;
} Rec;

typedef struct {
  u8 pad0[4];
  s32 node;
  u8 pad8[4];
  s32 idx;
  u8 pad10[8];
  Info *info;
  u8 pad1c[0xC];
  s32 a[4];
  s32 b[4];
  u8 pad48[4];
  Dim *dim;
  Rec *rec;
  s32 ctx;
} State;

s32 acquire_render_record_node(s32 node, s32 n, f32 t);
void advance_render_animation_node(s32 node, f32 t);
void collect_render_node_graph(s32 node, s32 flag);
void set_resource_translation_context(s32 ctx, s32 flags);
extern s8 D_00457440[];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern State *D_00470958;

void FUN_002ea940(void)
{
  State *s;
  s32 idx;
  s32 hi;
  s32 lo;
  s32 n;
  State *g;
  Info *info;
  s32 ctx;

  g = D_00470958;
  g->idx = 1;
  idx = g->idx;
  s = D_00470958;
  info = g->info;
  lo = info->b2;
  hi = info->b1;
  if (s->node != 0)
  {
    collect_render_node_graph(s->node, 1);
    s->node = 0;
  }
  n = lo + hi * 8;
  if (0.75f * (f32) s->a[lo] < (f32) s->dim->w || 0.75f * (f32) s->b[lo] < (f32) s->dim->h)
  {
    n += 4;
  }
  s->node = acquire_render_record_node(s->rec->nodes[D_00457440[n] + idx], n, 0.0f);
  ctx = s->ctx;
  D_00470704 = ctx;
  D_0047070C = 0x05000000;
  D_00470708 = 0;
  set_resource_translation_context(ctx, 0x05000000);
  D_00470238 = 0;
  advance_render_animation_node(s->node, 0.0f);
}
