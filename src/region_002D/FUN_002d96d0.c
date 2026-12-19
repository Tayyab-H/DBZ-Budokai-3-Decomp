#include "m2c_prelude.h"

void FUN_002d9770(s32 arg0, f32 arg1);
extern M2C_UNK D_002D96B0[];
extern s8 D_004703F4;
extern u8 *D_00470934;

void FUN_002d96d0(void)
{
  f32 temp_f1;
  f32 var_f2;
  u8 *temp_s0;
  temp_s0 = D_00470934;
  FUN_002d9770(0, (*((f32 *) (((s8 *) temp_s0) + 0x38C))) / 15.0f);
  if (D_004703F4 != 3)
  {
    var_f2 = 1.0f;
  }
  else
  {
    var_f2 = 1.2f;
  }
  temp_f1 = (*((f32 *) (((s8 *) temp_s0) + 0x38C))) + var_f2;
  *((f32 *) (((s8 *) temp_s0) + 0x38C)) = (*((f32 *) (((s8 *) temp_s0) + 0x38C))) + var_f2;
  if (!(temp_f1 < 15.0f))
  {
    *((f32 *) (temp_s0 + 0x38C)) = 0.0f;
    *((M2C_UNK **) (((s8 *) temp_s0) + 0x354)) = &(*D_002D96B0);
  }
}

