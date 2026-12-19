#include "m2c_prelude.h"

M2C_UNK FUN_001a3610();
M2C_UNK FUN_001a36e0();
M2C_UNK retire_tcb_record();
extern s8 D_004703F4;
extern u8 *D_00470934;

void FUN_002dbf20(s32 arg0)
{
  f32 temp_f1;
  f32 var_f2;
  s32 temp_s1;
  u8 *temp_s0;
  temp_s0 = D_00470934;
  temp_s1 = *((s32 *) (((s8 *) temp_s0) + 0x330));
  if ((((s32 *) (temp_s0 + 0x334))[temp_s1]) != (-1))
  {
    FUN_001a36e0(temp_s1, 0x80);
    if (D_004703F4 != 3)
    {
      var_f2 = 1.0f;
    }
    else
    {
      var_f2 = 1.2f;
    }
    temp_f1 = (*((f32 *) (((s8 *) temp_s0) + 0x32C)) = (*((f32 *) (((s8 *) temp_s0) + 0x32C))) + var_f2);
    if (!(temp_f1 <= 60.0f))
    {
      FUN_001a3610(temp_s1);
      retire_tcb_record(arg0);
      *((s32 *) (((s8 *) temp_s0) + 0x328)) = 0;
    }
  }
}

