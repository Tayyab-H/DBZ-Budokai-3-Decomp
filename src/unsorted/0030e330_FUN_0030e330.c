#include "m2c_prelude.h"

void advance_render_animation_node(s32 arg0, f32 arg1);
M2C_UNK collect_and_render_records_for_node();
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_0030e330(void *arg0)
{
  s8 *new_var;
  f32 temp_f1;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_s0;
  void *temp_s1;
  temp_s1 = ((u8 *) arg0) + 0x30;
  temp_s0 = *((s32 *) (((s8 *) arg0) + 0x38));
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x34));
  D_00470704 = temp_a0;
  D_0047070C = 0x3000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x3000);
  new_var = (s8 *) temp_s1;
  D_00470238 = 0;
  if (temp_s0 != 0)
  {
    advance_render_animation_node(temp_s0, 1.0f);
    collect_and_render_records_for_node(temp_s0);
  }
  temp_f1 = (*((f32 *) (((s8 *) temp_s1) + 0xC))) + D_004703BC;
  *((f32 *) (((s8 *) temp_s1) + 0xC)) = temp_f1;
  if (!(temp_f1 < 14116.0f))
  {
    temp_a0_2 = *((s32 *) (((s8 *) temp_s1) + 8));
    if (temp_a0_2 != 0)
    {
      collect_render_node_graph(temp_a0_2, 1);
      *((s32 *) (new_var + 8)) = 0;
    }
    *((s32 *) (((s8 *) arg0) + 0x1C)) = 0;
  }
}



