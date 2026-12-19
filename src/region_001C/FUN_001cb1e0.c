#include "m2c_prelude.h"

s32 advance_pseudorandom_state(s32 range);

s32 FUN_001cb1e0(void *arg0, void *arg1)
{
  f32 var_f1;
  unsigned int temp_v0;
  temp_v0 = advance_pseudorandom_state((double) 0x20);
  if (temp_v0 >= 0)
  {
    temp_v0 = temp_v0;
    var_f1 = (f32) temp_v0;
  }
  else
  {
    temp_v0 = (u32) temp_v0;
    temp_v0 = temp_v0 >> 1;
    var_f1 = 2.0f * ((f32) (temp_v0 | (temp_v0 & 1)));
  }
  *((f32 *) (((s8 *) arg1) + 0x40)) = (f32) (var_f1 / 2.1474836e9f);
  return 1;
}


