#include "m2c_prelude.h"

M2C_UNK FUN_0020f870();
M2C_UNK release_pool_block();
M2C_UNK set_record_word_0x38_to_minus_one();
extern M2C_UNK D_00568C90[];

void FUN_00212570(u8 *arg0)
{
  s16 temp_a1;
  s8 *new_var;
  s32 temp_a0;
  s8 *new_var3;
  s32 temp_a0_2;
  u8 *temp_s2;
  new_var3 = (s8 *) (((u8 *) arg0) + 0x20);
  new_var3 = new_var3 + 0x46;
  temp_a1 = *((s16 *) (((s8 *) arg0) + 0x66));
  temp_a0 = *((s32 *) (arg0 + 0x10));
  temp_s2 = (temp_s2 = &(*D_00568C90)) + (temp_a1 * 0x2140);
  if (temp_a0 != 0)
  {
    set_record_word_0x38_to_minus_one(temp_a0, temp_a1);
    *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
  }
  temp_a0_2 = *((s32 *) (((s8 *) temp_s2) + 0x9C));
  new_var = (s8 *) temp_s2;
  if (temp_a0_2 != 0)
  {
    release_pool_block(temp_a0_2);
    *((s32 *) (new_var + 0x9C)) = 0;
  }
  FUN_0020f870(*((s16 *) new_var3));
}




