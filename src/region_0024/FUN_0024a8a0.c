#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
M2C_UNK set_record_word_0x38_to_minus_one();

void FUN_0024a8a0(void *arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s8 *new_var;
  new_var = (s8 *) arg0;
  temp_a0 = *((s32 *) (new_var + 0x44));
  if (temp_a0 != 0)
  {
    set_record_word_0x38_to_minus_one(temp_a0);
    *((s32 *) (((s8 *) arg0) + 0x44)) = 0;
  }
  temp_a0_2 = *((s32 *) (new_var + 0x40));
  if (temp_a0_2 != 0)
  {
    retire_tcb_record(temp_a0_2);
    *((s32 *) (((s8 *) arg0) + 0x40)) = 0;
  }
}

