#include "m2c_prelude.h"

M2C_UNK set_record_word_0x38_to_minus_one();

void FUN_00212650(void *arg0)
{
  s32 temp_a0;
  s8 *new_var;
  new_var = (s8 *) arg0;
  temp_a0 = *((s32 *) (new_var + 0x10));
  if (temp_a0 != 0)
  {
    set_record_word_0x38_to_minus_one(temp_a0);
    *((s32 *) (new_var + 0x10)) = 0;
  }
}

