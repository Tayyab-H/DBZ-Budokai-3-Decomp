#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
M2C_UNK release_file_work_reference();
extern M2C_UNK D_005BC9E0[];

s32 FUN_002aea40(s32 **arg0, u8 *arg1)
{
  s8 *new_var;
  s32 *temp_s0;
  s32 *temp_s3;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a1;
  s32 var_s1;
  s32 temp_a1_2;
  s32 var_s0;
  temp_a1 = *(*((s32 **) (((s8 *) arg1) + 0x2C)));
  if (temp_a1 != (-1))
  {
    temp_a1_2 = *(*arg0);
    new_var = &(*D_005BC9E0);
    temp_s0 = (temp_a1 * 0xD0) + (new_var + (temp_a1_2 * 0x1A0));
    temp_a0 = *temp_s0;
    if (temp_a0 != 0)
    {
      release_file_work_reference(temp_a0, temp_a1_2);
    }
    memset_001258f8(temp_s0, 0, 0xD0);
  }
  else
  {
    var_s1 = 0;
    var_s0 = 0;
    do
    {
      temp_s3 = var_s0 + ((new_var = &(*D_005BC9E0)) + ((*(*arg0)) * 0x1A0));
      temp_a0_2 = *temp_s3;
      if (temp_a0_2 != 0)
      {
        release_file_work_reference(temp_a0_2);
      }
      memset_001258f8(temp_s3, 0, 0xD0);
      var_s1 += 1;
      var_s0 += 0xD0;
    }
    while (var_s1 < 2);
  }
  return 1;
}


