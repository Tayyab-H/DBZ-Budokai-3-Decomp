#include "m2c_prelude.h"

s32 create_ordered_resource_record_for_descriptor();
M2C_UNK set_record_word_0x38_to_minus_one();
extern M2C_UNK D_0058EE50[];

s32 FUN_00260a30(void *arg0, u8 *arg1)
{
  s32 new_var2;
  s32 *temp_s0;
  s32 temp_a0;
  s32 temp_s1;
  s32 temp_s2;
  u8 *temp_v1;
  s32 *new_var;
  temp_v1 = *((u8 **) (((s8 *) arg1) + 0x2C));
  new_var2 = *((s32 *) (((s8 *) temp_v1) + 4));
  temp_s2 = new_var2;
  temp_s1 = *((s32 *) (((s8 *) temp_v1) + 0));
  new_var = ((s32 *) D_0058EE50) + *((s32 *) (((s8 *) temp_v1) + 8));
  temp_s0 = new_var;
  temp_a0 = *temp_s0;
  if (temp_a0 != 0)
  {
    set_record_word_0x38_to_minus_one(temp_a0);
    *temp_s0 = 0;
  }
  *temp_s0 = create_ordered_resource_record_for_descriptor(temp_s1, 0x10001, temp_s2);
  return 1;
}

