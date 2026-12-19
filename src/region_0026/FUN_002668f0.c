#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002668f0(void *arg0)
{
  s8 *new_var3;
  s32 temp_a0;
  s32 temp_a0_10;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s32 temp_a0_6;
  s8 *new_var2;
  s8 *new_var;
  s32 temp_a0_7;
  s32 temp_a0_8;
  s32 temp_a0_9;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) (((s8 *) arg0) + 0x54));
  if (temp_a0_2 != 0)
  {
    collect_render_node_graph(temp_a0_2, 1);
  }
  new_var3 = (s8 *) arg0;
  { void *p1 = *((void **) (new_var3 + 0)); void *p2 = *((void **) ((s8 *) p1 + 0x1C)); *((s32 *) (new_var3 + 0x54)) = acquire_render_record_node(*((s32 *) ((s8 *) p2 + 0xF8)), 0.0f); }
  temp_a0_3 = *((s32 *) (new_var3 + 0x58));
  new_var2 = new_var3;
  if (temp_a0_3 != 0)
  {
    collect_render_node_graph(temp_a0_3, 1);
  }
  { void *p1 = *((void **) (new_var2 + 0)); void *p2 = *((void **) ((s8 *) p1 + 0x1C)); *((s32 *) (new_var2 + 0x58)) = acquire_render_record_node(*((s32 *) ((s8 *) p2 + 0x11C)), 0); }
  temp_a0_4 = *((s32 *) (new_var2 + 0x88));
  if (temp_a0_4 != 0)
  {
    collect_render_node_graph(temp_a0_4, 1);
  }
  { void *p1 = *((void **) (new_var3 + 0)); void *p2 = *((void **) ((s8 *) p1 + 0x1C)); *((s32 *) (new_var2 + 0x88)) = acquire_render_record_node(*((s32 *) ((s8 *) p2 + 0x144)), 0); }
  temp_a0_5 = *((s32 *) (new_var3 + 4));
  D_00470704 = temp_a0_5;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_5, 0x1000);
  D_00470238 = 0;
  temp_a0_6 = *((s32 *) (new_var3 + 0x80));
  if (temp_a0_6 != 0)
  {
    collect_render_node_graph(temp_a0_6, 1);
  }
  { void *p1 = *((void **) (new_var3 + 0)); void *p2 = *((void **) ((s8 *) p1 + 0x1C)); *((s32 *) (new_var3 + 0x80)) = acquire_render_record_node(*((s32 *) ((s8 *) p2 + 0x104)), 0); }
  temp_a0_7 = *((s32 *) (new_var3 + 0x84));
  if (temp_a0_7 != 0)
  {
    collect_render_node_graph(temp_a0_7, 1);
  }
  { void *p1 = *((void **) (new_var3 + 0)); void *p2 = *((void **) ((s8 *) p1 + 0x1C)); *((s32 *) (new_var3 + 0x84)) = acquire_render_record_node(*((s32 *) ((s8 *) p2 + 0x110)), 0); }
  temp_a0_8 = *((s32 *) (new_var3 + 4));
  D_00470704 = temp_a0_8;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_8, 0x1000);
  D_00470238 = 0;
  temp_a0_9 = *((s32 *) (new_var3 + 0x4C));
  if (temp_a0_9 != 0)
  {
    collect_render_node_graph(temp_a0_9, 1);
  }
  new_var = new_var3;
  { void *p1 = *((void **) (new_var + 0)); void *p2 = *((void **) ((s8 *) p1 + 0x1C)); *((s32 *) (new_var + 0x4C)) = acquire_render_record_node(*((s32 *) ((s8 *) p2 + 0xAC)), 0); }
  temp_a0_10 = *((s32 *) (new_var + 0x50));
  if (temp_a0_10 != 0)
  {
    collect_render_node_graph(temp_a0_10, 1);
  }
  { void *p1 = *((void **) (new_var + 0)); void *p2 = *((void **) ((s8 *) p1 + 0x1C)); *((s32 *) (new_var + 0x50)) = acquire_render_record_node(*((s32 *) ((s8 *) p2 + 0xB8)), 0); }
  *((s32 *) (new_var + 0x9C)) = 0;
  *((s16 *) (new_var + 0x94)) = 5;
}
