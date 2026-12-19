#include "m2c_prelude.h"

s32 acquire_render_record_node(s32 a, float f);
void collect_render_node_graph(s32 a, s32 b);
void set_resource_translation_context(s32 a, s32 b);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

typedef struct { u8 pad[0x1C]; s32 *tbl; } Inner;
typedef struct {
  Inner *in; s32 ctx; u8 p8[0x1C];
  s32 n24; s32 n28; u8 p2c[8]; s32 n34; s32 n38; u8 p3c[0x70]; u8 idx;
} Obj;

void FUN_002c15e0(Obj *a)
{
  s32 c = a->ctx;
  D_00470704 = c;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(c, 0x2000);
  D_00470238 = 0;
  if (a->n34 != 0) collect_render_node_graph(a->n34, 1);
  if (a->idx > 0) a->n34 = acquire_render_record_node(a->in->tbl[0x68 / 4], 0.0f);
  else a->n34 = 0;
  if (a->n38 != 0) collect_render_node_graph(a->n38, 1);
  if (a->idx < 7) a->n38 = acquire_render_record_node(a->in->tbl[0x6C / 4], 0.0f);
  else a->n38 = 0;
  if (a->n24 != 0) collect_render_node_graph(a->n24, 1);
  a->n24 = acquire_render_record_node(a->in->tbl[(s32)(a->idx + 0x12)], 0.0f);
  if (a->n28 != 0) collect_render_node_graph(a->n28, 1);
  a->n28 = acquire_render_record_node(a->in->tbl[0xB8 / 4], 0.0f);
}
