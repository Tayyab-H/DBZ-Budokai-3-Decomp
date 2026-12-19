#include "m2c_prelude.h"

s32 acquire_render_record_node(s32 a, float b);
void collect_render_node_graph(s32 a, s32 b);
void set_resource_translation_context(s32 a, s32 b);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

typedef struct { u8 pad[0x1C]; s32 *tbl; } Inner;
typedef struct {
  Inner *in; s32 r4; u8 p8[0x1C]; s32 n24; s32 n28; u8 p2c[8]; s32 n34; s32 n38;
  u8 p3c[0xAB - 0x3C]; u8 ab; u8 ac; u8 ad;
} Obj;

void FUN_002c1720(Obj *o)
{
  s32 r = o->r4;
  D_00470704 = r;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(r, 0x2000);
  D_00470238 = 0;
  if (o->n24 != 0) collect_render_node_graph(o->n24, 1);
  o->n24 = acquire_render_record_node(*(s32 *)((u8 *)o->in->tbl + (o->ab + 0x2A) * 4), 0.0f);
  if (o->n28 != 0) {
    collect_render_node_graph(o->n28, 1);
    o->n28 = 0;
  }
  if (o->n34 != 0) collect_render_node_graph(o->n34, 1);
  if (o->ab != 0) o->n34 = acquire_render_record_node(o->in->tbl[0x68 / 4], 0.0f);
  else o->n34 = 0;
  if (o->n38 != 0) collect_render_node_graph(o->n38, 1);
  if (o->ab < o->ad || o->ab < 2) o->n38 = acquire_render_record_node(o->in->tbl[0x6C / 4], 0.0f);
  else o->n38 = 0;
}
