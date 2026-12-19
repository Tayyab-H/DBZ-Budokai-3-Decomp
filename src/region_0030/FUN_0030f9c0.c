#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
void advance_render_animation_node(s32 a, f32 b);
s32 build_render_node_from_source(s32 a, f32 b);
M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047099C;
extern void FUN_0030f8d0();

void FUN_0030f9c0(u8 *arg0)
{
  M2C_UNK *var_v0;
  f32 temp_f1;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  u8 *temp_s0;
  u8 *temp_s1;
  u8 *temp_s2;
  volatile unsigned int new_var2;
  s16 *new_var;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  new_var++;
  new_var = (s8 *) temp_s0;
  temp_f1 = (*((f32 *) (new_var + 0x8))) - D_004703BC;
  *((f32 *) (new_var + 0x8)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((f32 *) (new_var + 0x8)) = 30.0f;
    temp_s2 = D_0047099C;
    temp_a0 = *((s32 *) (((s8 *) temp_s2) + 0xC));
    D_00470704 = temp_a0;
    D_0047070C = 0x6000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x6000);
    D_00470238 = 0;
    temp_a0_2 = *((s32 *) (new_var + 0));
    if (temp_a0_2 != 0)
    {
      var_v0 = (void *) 0;
      collect_render_node_graph(temp_a0_2, 1);
    }
    *((s32 *) (new_var + 0)) = build_render_node_from_source(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) (*((u8 **) (((s8 *) temp_s2) + 8)))) + 0x14)))) + 0x8)), 0.0f);
    var_v0 = ((&FUN_0030f8d0) == 0) ? ((void *) 0) : (&FUN_0030f8d0);
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v0;
  }
  temp_s1 = D_0047099C;
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  temp_a0_3 = *((s32 *) (((s8 *) temp_s1) + 0xC));
  D_00470704 = temp_a0_3;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_3, 0x6000);
  D_00470238 = 0;
  temp_a0_4 = *((s32 *) (new_var + 0));
  if (temp_a0_4 != 0)
  {
    advance_render_animation_node(temp_a0_4, 1.0f);
    collect_render_queue_records(*((s32 *) (new_var + 0)));
  }
  temp_s2 = new_var;
  temp_a0_5 = *((s32 *) (temp_s2 + 4));
  if (temp_a0_5 != 0)
  {
    advance_render_animation_node(temp_a0_5, 1.0f);
    collect_render_queue_records(*((s32 *) (((s8 *) temp_s0) + 4)));
  }
  new_var--;
}











