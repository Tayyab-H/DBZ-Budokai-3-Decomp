#include "m2c_prelude.h"
s32 has_adjacent_one_zero_one_descriptor_pattern(u8 *arg0)
{
  u8 *temp_t0;
  s32 temp_a3;
  s32 var_a2;
  s32 var_v0;
  s32 temp_a1_2;
  s32 temp_a0;
  u8 *temp_a0_2;
  u8 *temp_a1;
  u8 *temp_v1;
  temp_t0 = arg0 + 0x164;
  temp_a1_2 = *((s32 *) (arg0 + 0x50));
  if (temp_a1_2 <= 0)
  {
    return 0;
  }
  temp_a3 = *((s32 *) (arg0 + 0x60));
  temp_a1 = temp_t0 + (temp_a3 * 4);
  if ((*((s16 *) temp_a1)) != 1)
  {
    return 0;
  }
  var_a2 = *((s16 *) (temp_a1 + 2));
  if (var_a2 > 0)
  {
    return 0;
    temp_a1_2 = *((s32 *) (arg0 + 0x414));
  }
  if (var_a2 < -14)
  {
    return 0;
  }
  var_a2 = (var_a2 < 0) ? (-var_a2) : (var_a2);
  temp_a0 = (temp_a3 - 1) & 0x1F;
  temp_v1 = temp_t0 + (temp_a0 * 4);
  if ((*((s16 *) temp_v1)) != 0)
  {
    return 0;
  }
  var_v0 = *((s16 *) (temp_v1 + 2));
  if (var_v0 > 0)
  {
    return 0;
  }
  if (var_v0 < (-9))
  {
    return 0;
  }
  var_v0 = (var_v0 < 0) ? (-var_v0) : (var_v0);
  var_a2 += var_v0;
  temp_a0_2 = temp_t0 + (((temp_a0 - 1) & 0x1F) * 4);
  if ((*((s16 *) temp_a0_2)) != 1)
  {
    return 0;
  }
  var_v0 = *((s16 *) (temp_a0_2 + 2));
  if (var_v0 > 0)
  {
    return 0;
  }
  if (var_v0 < (-9))
  {
    return 0;
  }
  var_v0 = (var_v0 < 0) ? (-var_v0) : (var_v0);
  var_a2 += var_v0;
  if (temp_a1_2 < var_a2)
  {
    return 0;
  }
  return 1;
}


