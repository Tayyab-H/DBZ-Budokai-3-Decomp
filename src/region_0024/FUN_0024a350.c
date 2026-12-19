#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_0046FE54;

void FUN_0024a350(u8 *arg0)
{
  s8 *new_var2;
  unsigned int new_var4;
  s16 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 var_s2;
  s32 temp_s0;
  s32 temp_s0_2;
  s32 var_s1;
  s8 *new_var;
  s32 *new_var3;
  temp_s0 = *((s32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 8)))) + 0x1350));
  if ((*((s32 *) (((s8 *) (new_var3 = arg0)) + 0x54))) != 0)
  {
    set_record_word_0x38_to_minus_one(*((s32 *) (((s8 *) arg0) + 0x54)));
    *((s32 *) (((s8 *) new_var3) + 0x54)) = 0;
  }
  new_var3 = (s32 *) ((new_var2 = (s8 *) arg0) + 0x58);
  temp_a0_2 = *new_var3;
  if (temp_a0_2 != 0)
  {
    set_record_word_0x38_to_minus_one(temp_a0_2);
    *((s32 *) (((s8 *) arg0) + 0x58)) = 0;
  }
  temp_s0_2 = temp_s0;
  temp_s0_2 = temp_s0_2 * 0x10;
  var_s2 = 0;
  var_s1 = 0;
  do
  {
    temp_a0_2 = temp_s0_2 + D_0046FE54;
    temp_a0_3 = *((s32 *) (((s8 *) (temp_a0_2 + var_s1)) + 0x14));
    if (temp_a0_3 != 0)
    {
      retire_tcb_record(temp_a0_3);
    }
    var_s2 += 1;
    *((s32 *) (((s8 *) ((temp_s0_2 + D_0046FE54) + (new_var4 = var_s1))) + 0x14)) = 0;
    temp_a0_2 = temp_s0_2 + D_0046FE54;
    *((s32 *) (((s8 *) (temp_a0_2 + var_s1)) + 0x34)) = 0;
    var_s1 += 4;
  }
  while (var_s2 < 4);
  temp_a0_4 = *((s32 *) (((s8 *) arg0) + 0x50));
  new_var = (s8 *) arg0;
  if (temp_a0_4 != 0)
  {
    retire_tcb_record(temp_a0_4);
    *((s32 *) (new_var + 0x50)) = 0;
  }
}





