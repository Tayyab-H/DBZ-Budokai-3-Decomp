#include "m2c_prelude.h"

s32 character_cloth_grid_storage_size(s32 arg0, s32 arg1, s32 arg2)
{
  int new_var;
  s32 temp_a3;
  s32 temp_t1;
  temp_t1 = arg0 - 1;
  temp_a3 = arg1;
  temp_a3 = temp_a3 - 1;
  new_var = ((temp_t1 * arg1) + (temp_a3 * arg0)) + ((temp_t1 * temp_a3) * 2);
  return (arg2 << 6) + (((new_var * 0x10) + 0x80) + ((arg0 * arg1) << 7));
}

