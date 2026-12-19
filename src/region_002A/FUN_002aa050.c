#include "m2c_prelude.h"

M2C_UNK release_file_work_reference();
extern u8 D_005BCD20[];

void FUN_002aa050(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 temp_a0;
  s32 temp_a2;
  u8 *temp_s2;
  s32 new_var;
  temp_a2 = arg0 * 0xA0;
  temp_a0 = temp_a2;
  temp_s2 = (arg1 * 0x28) + (D_005BCD20 + temp_a0);
  temp_a0 = *((s32 *) (((s8 *) temp_s2) + 0));
  if (temp_a0 != 0)
  {
    release_file_work_reference(new_var = temp_a0, new_var);
    *((s32 *) (((s8 *) temp_s2) + 0)) = 0;
  }
  *((s32 *) (((s8 *) temp_s2) + 0)) = arg2;
  *((s32 *) (((s8 *) temp_s2) + 8)) = arg3;
}


