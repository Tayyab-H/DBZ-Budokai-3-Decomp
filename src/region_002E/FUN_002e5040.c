#include "m2c_prelude.h"

s32 build_render_node_from_source(s32 source, float value);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002e5040(u8 *arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s8 *new_var;
  s32 temp_a0_6;
  temp_a0 = *((s32 *)(arg0 + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x7000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x7000);
  new_var = (s8 *)arg0;
  D_00470238 = 0;
  temp_a0_2 = *((s32 *)(new_var + 0x10));
  if (temp_a0_2 != 0) {
    collect_render_node_graph(temp_a0_2, 0);
  }
  *((s32 *)(arg0 + 0x10)) = build_render_node_from_source((*(s32 **)(*(u8 **)arg0 + 0x14))[0], 0.0f);
  temp_a0_3 = *((s32 *)(new_var + 0x18));
  if (temp_a0_3 != 0) {
    collect_render_node_graph(temp_a0_3, 0);
  }
  *((s32 *)(arg0 + 0x18)) = build_render_node_from_source((*(s32 **)(*(u8 **)arg0 + 0x14))[1], 0.0f);
  temp_a0_4 = *((s32 *)(new_var + 0x14));
  if (temp_a0_4 != 0) {
    collect_render_node_graph(temp_a0_4, 0);
  }
  *((s32 *)(arg0 + 0x14)) = build_render_node_from_source((*(s32 **)(*(u8 **)arg0 + 0x14))[5], 0.0f);
  temp_a0_5 = *((s32 *)(new_var + 0x1C));
  if (temp_a0_5 != 0) {
    collect_render_node_graph(temp_a0_5, 0);
  }
  *((s32 *)(arg0 + 0x1C)) = build_render_node_from_source((*(s32 **)(*(u8 **)arg0 + 0x14))[8], 0.0f);
  temp_a0_6 = *((s32 *)(new_var + 0x24));
  if (temp_a0_6 != 0) {
    collect_render_node_graph(temp_a0_6, 0);
  }
  *((s32 *)(new_var + 0x24)) = build_render_node_from_source((*(s32 **)(*(u8 **)arg0 + 0x14))[10], 0.0f);
}
