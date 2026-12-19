#include "m2c_prelude.h"

void dispatch_transform_channel_sample(u32 a0, s32 a1, s32 a2, f32 a3);
f32 get_render_scalar_value();
s32 is_render_feature_bit_0_set();

void character_light_update_mode_5(void *arg0)
{
  f32 temp_f1;
  s8 *new_var;
  s8 *new_var2;
  s32 temp_a0;
  new_var = (s8 *) arg0;
  if (!((*((s32 *) (new_var + 0x30))) & 2))
  {
    dispatch_transform_channel_sample((unsigned int) (*((s32 *) (new_var + 0))), *((s32 *) (new_var + 0x20)), *((s32 *) (new_var + 0x24)), *((f32 *) (new_var + 0x28)));
  }
  if (is_render_feature_bit_0_set() == 0)
  {
    if (!((*((s32 *) (new_var + 0x30))) & 2))
    {
      *((f32 *) (new_var + 0x28)) = (f32) ((*((f32 *) (new_var + 0x28))) + ((*((f32 *) (new_var + 0x34))) * get_render_scalar_value()));
      temp_a0 = *((s32 *) (new_var + 0x2C));
      temp_f1 = *((f32 *) (new_var + 0x28));
      if (!(temp_f1 < ((f32) temp_a0)))
      {
        if ((*((s32 *) (new_var + 0x30))) & 1)
        {
          *((f32 *) (new_var + 0x28)) = (f32) (temp_f1 - ((f32) (temp_a0 - 1)));
        }
        else
        {
          *((f32 *) (new_var + 0x28)) = (f32) (temp_a0 - 1);
        }
      }
    }
  }
}
