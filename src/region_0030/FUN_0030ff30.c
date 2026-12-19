#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
s32 acquire_render_record_node(s32, f32);
M2C_UNK advance_render_animation_node(s32, f32);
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
extern void FUN_0030fb00(u8 *);

void FUN_0030ff30(u8 *arg0)
{
  M2C_UNK *var_v1;
  f32 temp_f1;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  unsigned short new_var2;
  s8 *new_var;
  s32 temp_a0_5;
  u8 *temp_s0;
  u8 *temp_s2;
  u8 *temp_s2_2;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_s2 = D_0047099C;
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  temp_a0 = *((s32 *) (((s8 *) temp_s2) + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  new_var = (s8 *) temp_s0;
  set_resource_translation_context(temp_a0, 0x6000);
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) (new_var + 0));
  if (temp_a0_2 != 0)
  {
    advance_render_animation_node(temp_a0_2, 1.0f);
    collect_render_queue_records(*((s32 *) (new_var + 0)));
  }
  temp_a0_3 = *((s32 *) (new_var + 4));
  if (temp_a0_3 != 0)
  {
    advance_render_animation_node(temp_a0_3, 1.0f);
    collect_render_queue_records(*((s32 *) (new_var + 4)));
  }
  temp_f1 = (*((f32 *) (new_var + 0x10))) - D_004703BC;
  *((f32 *) (new_var + 0x10)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    temp_s2_2 = D_0047099C;
    temp_a0_4 = *((s32 *) (((s8 *) temp_s2_2) + 0xC));
    D_00470704 = temp_a0_4;
    D_0047070C = 0x6000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0_4, 0x6000);
    D_00470238 = 0;
    temp_a0_5 = *((s32 *) (new_var + 4));
    if (temp_a0_5 != 0)
    {
      collect_render_node_graph(temp_a0_5, 1);
    }
    *((s32 *) (((s8 *) temp_s0) + 4)) = acquire_render_record_node(*((s32 *) ((*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s2_2) + 8)))) + 0x1C))) + (((*((u8 *) (((s8 *) temp_s0) + 0xF))) + 0xE) * 4))), 0.0f);
    *((s8 *) (((s8 *) temp_s0) + 0xE)) = 3;
    {
      void (*fp)(u8 *) = FUN_0030fb00;
      ((struct { u8 pad[0x1C]; void (*cb)(u8 *); } *) arg0)->cb = (fp == 0) ? 0 : fp;
    }
  }
}
