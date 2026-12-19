#include "m2c_prelude.h"

void FUN_002d9770(s32 arg0, f32 arg1);
extern s8 D_004703F4;
extern u8 *D_00470934;

void FUN_002d95f0(void)
{
  f32 temp_f1;
  f32 temp_f1_2;
  f32 var_f12;
  f32 var_f2;
  u8 *temp_s0;
  temp_s0 = D_00470934;
  temp_f1 = *((f32 *) (((s8 *) temp_s0) + 0x38C));
  if (temp_f1 < 20.0f)
  {
    var_f12 = 1.0f - (temp_f1 / 20.0f);
  }
  else
  {
    var_f12 = 0.0f;
  }
  FUN_002d9770(0, var_f12);
  if (D_004703F4 != 3)
  {
    var_f2 = 1.0f;
  }
  else
  {
    var_f2 = 1.2f;
  }
  temp_f1_2 = (*((f32 *) (((s8 *) temp_s0) + 0x38C)) = (*((f32 *) (((s8 *) temp_s0) + 0x38C))) + var_f2);
  if (!(temp_f1_2 < 30.0f))
  {
    *((s32 *) (((s8 *) temp_s0) + 0x354)) = 0;
  }
}

