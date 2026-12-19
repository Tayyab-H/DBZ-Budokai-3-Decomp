#include "m2c_prelude.h"

M2C_UNK flush_render_queue_records();
M2C_UNK pop_render_state_record();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern M2C_UNK D_005BCD20[];

u8 FUN_002af0a0(u8 *arg0, u8 *arg1)
{
  f32 temp_f1;
  unsigned char new_var3;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a1;
  s32 temp_a1_2;
  s8 *new_var2;
  s8 *new_var;
  u8 *temp_s2;
  new_var2 = (new_var = (s8 *) arg0) + 0;
  temp_a1 = *((s32 *) (((s8 *) (*((u8 **) (((s8 *) arg1) + 0x2C)))) + 4));
  temp_a0 = temp_a1 * 0x28;
  temp_s2 = (u8 *) D_005BCD20 + ((*(*((s32 **) new_var2))) * 0xA0);
  temp_s2 = (0, temp_a0 + temp_s2);
  pop_render_state_record(temp_a0, temp_a1 * 5);
  temp_a1 = *((s32 *) (((s8 *) temp_s2) + 0x10));
  temp_a1_2 = *((s32 *) (((s8 *) temp_s2) + 0x14));
  temp_a0_2 = *((s32 *) (((s8 *) temp_s2) + 8));
  D_00470704 = temp_a0_2;
  D_0047070C = temp_a1_2;
  D_00470708 = temp_a1;
  set_resource_translation_context(temp_a0_2, temp_a1_2);
  D_00470238 = temp_a1;
  flush_render_queue_records();
  temp_f1 = (*((f32 *) (new_var + 0x30))) - 1.0f;
  *((f32 *) (new_var + 0x30)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((s32 *) (new_var + 0x10)) = 0;
    return 1;
  }
  new_var3 = 3;
  if (temp_a1)
  {
    return new_var3;
  }
  else
  {
    return 3;
  }
}




