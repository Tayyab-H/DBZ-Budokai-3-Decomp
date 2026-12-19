#include "m2c_prelude.h"

s32 acquire_render_record_node(s32 a, float b);
s32 build_render_node_from_source(s32 a, float b);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00286840(u8 *arg0)
{
  s32 temp_a0;
  s32 temp_a0_10;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s32 temp_a0_6;
  s32 temp_a0_7;
  s8 *new_var;
  s8 *new_var2;
  s32 temp_a0_8;
  s32 temp_a0_9;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x7000;
  D_00470708 = 0;
  new_var2 = (s8 *) arg0;
  set_resource_translation_context(temp_a0, 0x7000);
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) (((s8 *) arg0) + 0x14));
  if (temp_a0_2 != 0)
  {
    collect_render_node_graph(temp_a0_2, 1);
  }
  *((s32 *) (new_var2 + 0x14)) = build_render_node_from_source(*((s32 *) (((s8 *) (*(((s32 *)((u8 *)(*((u8 **) (((s8 *) arg0) + 0))) + 0x14))))) + 8)), 0.0f);
  new_var = (s8 *) arg0;
  temp_a0_3 = *((s32 *) (((s8 *) arg0) + 0x1C));
  if (temp_a0_3 != 0)
  {
    collect_render_node_graph(temp_a0_3, 1);
  }
  *((s32 *) (new_var + 0x1C)) = build_render_node_from_source(*((s32 *) (((s8 *) (*(((s32 *)((u8 *)(*((u8 **) (((s8 *) arg0) + 0))) + 0x14))))) + 0x3C)), 0.0f);
  temp_a0_4 = *((s32 *) (new_var + 0x20));
  if (temp_a0_4 != 0)
  {
    collect_render_node_graph(temp_a0_4, 1);
  }
  *((s32 *) (new_var + 0x20)) = acquire_render_record_node(*((s32 *) (((s8 *) (*(((s32 *)((u8 *)(*((u8 **) (new_var + 0))) + 0x1C))))) + 8)), 0.0f);
  temp_a0_5 = *((s32 *) (new_var + 0x24));
  if (temp_a0_5 != 0)
  {
    collect_render_node_graph(temp_a0_5, 1);
  }
  *((s32 *) (((s8 *) arg0) + 0x24)) = acquire_render_record_node(*((s32 *) (((s8 *) (*(((s32 *)((u8 *)(*((u8 **) (new_var + 0))) + 0x1C))))) + 0x14)), 0.0f);
  temp_a0_6 = *((s32 *) (new_var + 0x2C));
  if (temp_a0_6 != 0)
  {
    collect_render_node_graph(temp_a0_6, 1);
  }
  *((s32 *) (new_var + 0x2C)) = acquire_render_record_node(*((s32 *) (((s8 *) (*(((s32 *)((u8 *)(*((u8 **) (((s8 *) arg0) + 0))) + 0x1C))))) + 0x3C)), 0.0f);
  temp_a0_7 = *((s32 *) (((s8 *) arg0) + 0x30));
  if (temp_a0_7 != 0)
  {
    collect_render_node_graph(temp_a0_7, 1);
  }
  *((s32 *) (new_var + 0x30)) = acquire_render_record_node(*((s32 *) (((s8 *) (*(((s32 *)((u8 *)(*((u8 **) (new_var + 0))) + 0x1C))))) + 0x48)), 0.0f);
  temp_a0_8 = *((s32 *) (((s8 *) arg0) + 0x34));
  if (temp_a0_8 != 0)
  {
    collect_render_node_graph(temp_a0_8, 1);
  }
  *((s32 *) (new_var + 0x34)) = acquire_render_record_node(*((s32 *) (((s8 *) (*(((s32 *)((u8 *)(*((u8 **) (new_var + 0))) + 0x1C))))) + 0x54)), 0.0f);
  temp_a0_9 = *((s32 *) (new_var + 0x38));
  if (temp_a0_9 != 0)
  {
    collect_render_node_graph(temp_a0_9, 1);
  }
  *((s32 *) (new_var + 0x38)) = acquire_render_record_node(*((s32 *) (((s8 *) (*(((s32 *)((u8 *)(*((u8 **) (((s8 *) arg0) + 0))) + 0x1C))))) + 0x60)), 0.0f);
  temp_a0_10 = *((s32 *) (((s8 *) arg0) + 0x3C));
  if (temp_a0_10 != 0)
  {
    collect_render_node_graph(temp_a0_10, 1);
  }
  *((s32 *) (new_var + 0x3C)) = acquire_render_record_node(*((s32 *) (((s8 *) (*(((s32 *)((u8 *)(*((u8 **) (new_var + 0))) + 0x1C))))) + 0x70)), 0.0f);
}





