#include "m2c_prelude.h"

M2C_UNK FUN_001f0830();
M2C_UNK FUN_0027ea60();
M2C_UNK FUN_002804a0();
M2C_UNK FUN_00287c60();
M2C_UNK append_render_queue_record();
M2C_UNK begin_fade_increment_and_set_ready();
extern f32 D_004703BC;

void FUN_0027f9f0(u8 *arg0)
{
  s8 temp_v1_2;
  u8 *new_var2;
  u8 *temp_a0;
  s8 *new_var;
  u8 *temp_s0;
  u8 *temp_v1;
  new_var2 = arg0 + 0x30;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x38));
  FUN_0027ea60(temp_s0);
  new_var = (s8 *) temp_s0;
  temp_v1 = *((u8 **) (new_var + 0x38));
  *((f32 *) (((s8 *) temp_v1) + 0x5C)) = (f32) ((*((f32 *) (((s8 *) temp_v1) + 0x5C))) + (0.05f * D_004703BC));
  append_render_queue_record(*((u8 **) (new_var + 0x38)));
  temp_a0 = *((u8 **) (new_var + 0x38));
  if (!((*((f32 *) (((s8 *) temp_a0) + 0x5C))) < 1.0f))
  {
    if ((*((s32 *) (new_var + 8))) != 0)
    {
      FUN_00287c60(temp_a0);
      *((s32 *) (new_var + 8)) = 0;
    }
    FUN_002804a0();
    temp_v1_2 = *((s8 *) (((s8 *) new_var2) + 4));
    if (temp_v1_2 == 0)
    {
      FUN_001f0830(0xF, 0);
    }
    else
    {
      if (temp_v1_2 == 1)
      {
        FUN_001f0830(0x14, 0);
      }
    }
    begin_fade_increment_and_set_ready(0xA, 0);
  }
}

