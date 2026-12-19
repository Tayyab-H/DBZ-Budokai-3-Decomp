#include "m2c_prelude.h"

s32 acquire_render_record_node(s32 source, float value);
s32 build_render_node_from_source(s32 source, float value);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002ee360(void *arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s8 *new_var;
  s32 temp_a0_6;
  s32 temp_a0_7;
  s32 temp_a0_8;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x240));
  D_00470704 = temp_a0;
  D_0047070C = 0x4000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x4000);
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) (((s8 *) arg0) + 0x5C));
  new_var = (s8 *) arg0;
  if (temp_a0_2 != 0)
  {
    collect_render_node_graph(temp_a0_2, 1);
  }
  *((s32 *) (new_var + 0x5C)) = build_render_node_from_source(*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (new_var + 0x23C)))) + 0x14)))) + 8)), 0.0f);
  temp_a0_3 = *((s32 *) (new_var + 0x60));
  if (temp_a0_3 != 0)
  {
    collect_render_node_graph(temp_a0_3, 1);
  }
  *((s32 *) (new_var + 0x60)) = build_render_node_from_source(*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (new_var + 0x23C)))) + 0x14)))) + 0x14)), 0.0f);
  temp_a0_4 = *((s32 *) (new_var + 0x64));
  if (temp_a0_4 != 0)
  {
    collect_render_node_graph(temp_a0_4, 1);
  }
  *((s32 *) (new_var + 0x64)) = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (new_var + 0x23C)))) + 0x1C)))) + 0x2C)), 0.0f);
  temp_a0_5 = *((s32 *) (new_var + 0x68));
  if (temp_a0_5 != 0)
  {
    collect_render_node_graph(temp_a0_5, 1);
  }
  *((s32 *) (new_var + 0x68)) = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (new_var + 0x23C)))) + 0x1C)))) + 0x30)), 0.0f);
  temp_a0_6 = *((s32 *) (new_var + 0x6C));
  if (temp_a0_6 != 0)
  {
    collect_render_node_graph(temp_a0_6, 1);
  }
  *((s32 *) (new_var + 0x6C)) = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (new_var + 0x23C)))) + 0x1C)))) + 0x314)), 0.0f);
  temp_a0_7 = *((s32 *) (new_var + 0x70));
  if (temp_a0_7 != 0)
  {
    collect_render_node_graph(temp_a0_7, 1);
  }
  *((s32 *) (new_var + 0x70)) = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (new_var + 0x23C)))) + 0x1C)))) + 0x318)), 0.0f);
  temp_a0_8 = *((s32 *) (new_var + 0x74));
  if (temp_a0_8 != 0)
  {
    collect_render_node_graph(temp_a0_8, 1);
    *((s32 *) (new_var + 0x74)) = 0;
  }
}
