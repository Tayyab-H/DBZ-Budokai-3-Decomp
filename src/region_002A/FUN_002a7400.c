#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
M2C_UNK FUN_00143d60();
void FUN_00143f20(s32 arg0, s32 arg1, f32 arg2);
M2C_UNK FUN_002a6fd0();
void advance_render_animation_node(s32 arg0, f32 arg1);
M2C_UNK begin_fade_increment_with_callbacks();
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK set_render_runtime_word_00470714();
M2C_UNK set_resource_translation_context();
extern s32 D_004700A0;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004708D0;
extern s8 D_004708D4;
extern M2C_UNK D_00492FCE[];
extern s8 D_004B4B63[];
extern s16 D_004E05F8[];
extern f32 D_004E0614[];
extern s8 D_004E6560[];
extern s8 D_00511450[];
extern void FUN_002a7240();

void FUN_002a7400(u8 *arg0)
{
  M2C_UNK *var_v1;
  s32 temp_a0;
  s32 temp_s2;
  u8 *temp_a1;
  u8 *temp_s0;
  temp_s0 = D_004708D0;
  FUN_00133b50(0, 0);
  set_render_runtime_word_00470714(*D_004E05F8);
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0x78));
  D_00470704 = temp_a0;
  D_0047070C = 0x890100;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x890100);
  D_00470238 = 0;
  temp_s2 = *((s32 *) (((s8 *) temp_s0) + 0x80));
  push_render_state_record(0);
  push_render_state_record(0);
  advance_render_animation_node(temp_s2, 1.0f);
  pop_render_state_record();
  collect_render_queue_records(temp_s2);
  pop_render_state_record();
  FUN_002a6fd0();
  flush_render_queue_records();
  temp_s2 = *((u16 *) ((temp_a1 = &(*D_00492FCE)) + ((*D_004B4B63) * 0xB8)));
  if (temp_s2 & 0x4000)
  {
    var_v1 = D_004E0614;
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 3, 0);
    }
    if ((*((s32 *) (((s8 *) temp_s0) + 0x7C))) == 0)
    {
      if (D_004708D4 == 1)
      {
        temp_a1 = (&(*D_004E6560)) + ((*D_00511450) * 0x1210);
        D_004700A0 = *((s32 *) (((s8 *) temp_a1) + 0x1254));
        *((s32 *) (((s8 *) temp_a1) + 0x1254)) = -1;
      }
      D_004708D4 = 0;
      if ((*((s32 *) (((s8 *) temp_s0) + 0x14))) == 0x40000005)
      {
        begin_fade_increment_with_callbacks(0xA, 0, 0);
      }
    }
    *((s32 *) (((s8 *) temp_s0) + 0x98)) = 0;
    var_v1 = ((&FUN_002a7240) == ((void *) 0)) ? (void *) 0 : &FUN_002a7240;
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}






