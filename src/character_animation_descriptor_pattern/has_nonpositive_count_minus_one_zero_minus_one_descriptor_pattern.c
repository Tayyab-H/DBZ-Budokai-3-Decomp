#include "m2c_prelude.h"

s32 has_nonpositive_count_minus_one_zero_minus_one_descriptor_pattern(u8 *arg0)
{
  s32 var_v0;
  s32 var_v0_2;
  s32 temp_a0_2;
  u8 *temp_a2;
  s32 temp_a1;
  u8 *temp_a0;
  u8 *temp_a0_3;
  u8 *temp_v1;
  temp_a2 = arg0 + 0x64;
  if ((*((s32 *) (((s8 *) arg0) + 0x50))) > 0)
  {
    return 0;
  }
  temp_a1 = *((s32 *) (((s8 *) arg0) + 0x58));
  temp_a0 = temp_a2 + (temp_a1 * 4);
  if ((*((s16 *) (((s8 *) temp_a0) + 0))) != (-1))
  {
    return 0;
  }
  if ((*((s16 *) (((s8 *) temp_a0) + 2))) != 1)
  {
    return 0;
  }
  temp_a0_2 = (temp_a1 - 1) & 0x1F;
  temp_v1 = temp_a2 + (temp_a0_2 * 4);
  if ((*((s16 *) (((s8 *) temp_v1) + 0))) != 0)
  {
    return 0;
  }
  var_v0 = *((s16 *) (((s8 *) temp_v1) + 2));
  if (var_v0 < 0)
  {
    var_v0 = -var_v0;
  }
  if (var_v0 >= 9)
  {
    return 0;
  }
  temp_a0_3 = temp_a2 + (((temp_a0_2 - 1) & 0x1F) * 4);
  if ((*((s16 *) (((s8 *) temp_a0_3) + 0))) != (-1))
  {
    return 0;
  }
  var_v0_2 = *((s16 *) (((s8 *) temp_a0_3) + 2));
  if (var_v0_2 < 0)
  {
    var_v0_2 = -var_v0_2;
  }
  if (var_v0_2 >= 9)
  {
    return 0;
  }
  return 1;
}

