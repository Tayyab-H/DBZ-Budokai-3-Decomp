#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
M2C_UNK release_file_work_reference();
M2C_UNK release_transform_record();
extern M2C_UNK D_005BC440[];

s32 FUN_002aeb60(s32 **arg0, u8 *arg1)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s8 *new_var;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a1;
  s32 temp_v1;
  s32 var_s1;
  u8 *temp_s0;
  u8 *temp_s3;
  temp_v1 = *(*((s32 **) (((s8 *) arg1) + 0x2C)));
  if (temp_v1 != (-1))
  {
    new_var = &(*D_005BC440);
    temp_a1 = *(*arg0);
    temp_s0 = ((temp_v1 + 1) * 0x30) + (new_var + (temp_a1 * 0x90));
    temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0));
    if (temp_a0 != 0)
    {
      release_file_work_reference(temp_a0, temp_a1);
      temp_s0++;
      temp_s0 -= 1;
    }
    temp_a0_2 = *((s32 *) (((s8 *) temp_s0) + 8));
    if (temp_a0_2 != 0)
    {
      release_transform_record(temp_a0_2);
      var_s1 = 0;
    }
    memset_001258f8(temp_s0, 0, 0x30);
  }
  else
  {
    var_s1 = 0;
    temp_a1 = 0;
    do
    {
      temp_s3 = temp_a1 + ((new_var = &(*D_005BC440)) + ((*(*arg0)) * 0x90));
      temp_a0_3 = *((s32 *) (((s8 *) temp_s3) + 0));
      if (temp_a0_3 != 0)
      {
        release_file_work_reference(temp_a0_3);
      }
      temp_a0_4 = *((s32 *) (((s8 *) temp_s3) + 8));
      if (temp_a0_4 != 0)
      {
        release_transform_record(temp_a0_4);
      }
      memset_001258f8(temp_s3, 0, 0x30);
      var_s1 += 1;
      temp_a1 += 0x30;
    }
    while (var_s1 < 3);
  }
  return 1;
}





