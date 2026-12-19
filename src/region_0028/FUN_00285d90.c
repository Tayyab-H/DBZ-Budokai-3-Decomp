#include "m2c_prelude.h"

s32 FUN_0022bf80();
s32 advance_pseudorandom_state();
M2C_UNK advance_render_animation_node(s32, f32);
s32 build_render_node_from_source(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK set_resource_translation_context();
extern u8 D_0046B880[];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00285d90(u8 *arg0)
{
  s8 *new_var4;
  f32 var_f1;
  s32 temp_a0;
  s32 temp_a0_2;
  f32 new_var3;
  s32 temp_a1;
  s32 temp_s0;
  s8 *new_var2;
  u32 temp_v1_2;
  unsigned char new_var;
  s8 temp_a2;
  s8 temp_v1;
  temp_s0 = *((s32 *) (((s8 *) arg0) + 0x40));
  temp_a0 = *((s32 *) (((s8 *) arg0) + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x7000;
  new_var2 = (s8 *) arg0;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x7000);
  D_00470238 = 0;
  if (temp_s0 != 0)
  {
    if (FUN_0022bf80(temp_s0) == 0xFF)
    {
      *((s8 *) (((s8 *) arg0) + 0x268)) = (s8) ((*((s8 *) (((s8 *) arg0) + 0x268))) + 1);
      ;
      if ((*((s8 *) (new_var2 + 0x268))) > (3 - 1))
      {
        *((s8 *) (((s8 *) arg0) + 0x266)) = 1;
        temp_v1_2 = (advance_pseudorandom_state(0x20) + 1) & 7;
        if (temp_v1_2 >= 0)
        {
          new_var3 = (f32) temp_v1_2;
          var_f1 = new_var3;
        }
        else
        {
          var_f1 = 2.0f * ((f32) ((((u32) temp_v1_2) >> (temp_a0_2 = 1)) | (temp_v1_2 & temp_a0_2)));
        }
        *((f32 *) (((s8 *) arg0) + 0x280)) = (f32) (60.0f * var_f1);
        return;
      }
      if ((*((s8 *) (new_var2 + 0x268))) == 2)
      {
        *((s8 *) (((s8 *) arg0) + 0x266)) = 4;
      }
      temp_a0_2 = *((s32 *) (new_var2 + 0x40));
      if (temp_a0_2 != 0)
      {
        collect_render_node_graph(temp_a0_2, 1);
      }
      temp_a2 = *((s8 *) (new_var2 + 0x267));
      new_var4 = (s8 *) (*((u8 **) arg0));
      temp_v1 = *((s8 *) (new_var2 + 0x268));
      temp_a1 = temp_a2 * 3;
      new_var = *(temp_v1 + (D_0046B880 + temp_a1));
      *((s32 *) (new_var2 + 0x40)) = build_render_node_from_source(*((s32 *) ((*((s32 *) (new_var4 + 0x14))) + (new_var * 4))), 0.0f);
    }
    advance_render_animation_node(temp_s0, 1.0f);
    collect_render_queue_records(temp_s0);
  }
}

