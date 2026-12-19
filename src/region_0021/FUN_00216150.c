#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_0046FDD0;

void FUN_00216150(s32 arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_s0;
  s32 var_s1;
  s32 var_s0;
  if (arg0 == (-1))
  {
    var_s1 = 0;
    var_s0 = 0;
    do
    {
      temp_a0 = *((s32 *) (((s8 *) (D_0046FDD0 + var_s0)) + 0x188));
      if (temp_a0 != 0)
      {
        retire_tcb_record(temp_a0);
        *((s32 *) (((s8 *) (D_0046FDD0 + var_s0)) + 0x188)) = 0;
      }
      temp_a0_2 = *((s32 *) (((s8 *) (D_0046FDD0 + var_s0)) + 0x1A0));
      if (temp_a0_2 != 0)
      {
        set_record_word_0x38_to_minus_one(temp_a0_2);
        *((s32 *) (((s8 *) (D_0046FDD0 + var_s0)) + 0x1A0)) = 0;
      }
      var_s1 += 1;
      *((s32 *) (((s8 *) (D_0046FDD0 + var_s0)) + 0x190)) = 0;
      var_s0 += 4;
    }
    while (var_s1 < 2);
    return;
  }
  temp_s0 = arg0 * 4;
  temp_a0_3 = *((s32 *) (((s8 *) (temp_s0 + D_0046FDD0)) + 0x188));
  if (temp_a0_3 != 0)
  {
    retire_tcb_record(temp_a0_3);
    *((s32 *) (((s8 *) (temp_s0 + D_0046FDD0)) + 0x188)) = 0;
  }
  temp_a0_4 = *((s32 *) (((s8 *) (temp_s0 + D_0046FDD0)) + 0x1A0));
  if (temp_a0_4 != 0)
  {
    set_record_word_0x38_to_minus_one(temp_a0_4);
    *((s32 *) (((s8 *) (temp_s0 + D_0046FDD0)) + 0x1A0)) = 0;
  }
  *((s32 *) (((s8 *) (temp_s0 + D_0046FDD0)) + 0x190)) = 0;
}

