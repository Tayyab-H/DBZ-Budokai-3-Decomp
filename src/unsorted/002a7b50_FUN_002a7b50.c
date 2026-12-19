#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
f32 FUN_002b06a0();
M2C_UNK advance_render_animation_node(s32, f32);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK query_render_animation_mask(s32, f32);
M2C_UNK set_render_runtime_word_00470714();
M2C_UNK set_resource_translation_context();
extern s32 D_004700A0;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004708D0;
extern s8 D_004708D4;
extern s16 D_004E05F8[];
extern M2C_UNK D_004E6560[];
extern s8 D_00511450[];
extern void FUN_002a7940();

void FUN_002a7b50(u8 *arg0)
{
  M2C_UNK *var_v1;
  s32 temp_a0;
  u32 temp_s2;
  s8 *new_var;
  u8 *temp_a1;
  u8 *temp_s0;
  temp_s0 = D_004708D0;
  FUN_00133b50(0, 0);
  new_var = (s8 *) temp_s0;
  set_render_runtime_word_00470714(*D_004E05F8);
  temp_a0 = *((s32 *) (new_var + 0x78));
  D_00470704 = temp_a0;
  D_0047070C = 0x890000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x890000);
  D_00470238 = 0;
  D_00470238 = 0;
  temp_s2 = *((s32 *) (new_var + 0x80));
  push_render_state_record(0);
  push_render_state_record(0);
  advance_render_animation_node(temp_s2, 1.0f);
  pop_render_state_record();
  collect_render_queue_records(temp_s2);
  pop_render_state_record();
  flush_render_queue_records();
  *((f32 *) (new_var + 0x98)) = (f32) ((*((f32 *) (new_var + 0x98))) + FUN_002b06a0());
  query_render_animation_mask(*((s32 *) ((*((s32 *) (((s8 *) (*((u8 **) (new_var + 0x74)))) + 0x1C))) + ((*((s32 *) (new_var + 0x90))) * 4))), *((f32 *) (new_var + 0x98)));
  if (!((*((f32 *) (new_var + 0x98))) < 30.0f))
  {
    new_var++;
    new_var -= 1;
    var_v1 = &FUN_002a7940;
    *((f32 *) (new_var + 0x98)) = 0.0f;
    *((M2C_UNK **)(arg0 + 0x1C)) = var_v1 == 0 ? 0 : var_v1;
    if (D_004700A0 != (-1))
    {
      temp_a1 = (&(*(new_var = D_004E6560))) + ((*D_00511450) * 0x1210);
      *((s32 *) (((s8 *) temp_a1) + 0x1254)) = (s32) D_004700A0;
      *((s32 *) (((s8 *) temp_a1) + 0x1258)) = (s32) D_004700A0;
      D_004700A0 = -1;
      D_004708D4 = 1;
    }
  }
}






