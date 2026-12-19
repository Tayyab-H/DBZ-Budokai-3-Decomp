#include "m2c_prelude.h"

s64 FUN_002535d0();
M2C_UNK memcpy_00125740();
void set_render_record_value(s32 a, s32 b, float c);
extern u8 *D_0058BEB0[];

void FUN_0023a560(s32 arg0, void *arg1)
{
  u8 *temp_s0;
  s32 *new_var;
  u8 *temp_v0;
  s8 new_var2;
  temp_v0 = D_0058BEB0[arg0];
  temp_s0 = temp_v0 + 0x30;
  new_var = (s32 *) (((s8 *) temp_v0) + 0x30);
  memcpy_00125740(temp_s0 + 0x20, arg1, 0x10);
  if ((arg0 >= 0x1A) && (arg0 < 0x1E))
  {
    *new_var = 0;
    set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x10)), 1, 0.0f);
    new_var2 = FUN_002535d0(*((s32 *) (((s8 *) temp_s0) + 0x24)));
    *(s32 *) (temp_s0 + 0x28) = new_var2;
  }
}




