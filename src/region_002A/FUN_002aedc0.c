#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();

void FUN_002aedc0(void *arg0)
{
  s32 temp_a0;
  s32 *new_var;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  long long temp_a0_6;
  s32 temp_a0_7;
  s32 temp_a0_8;
  s32 var_s0_2;
  s32 var_s1;
  u8 *var_s0;
  u8 *var_s1_2;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0));
  if (temp_a0 != 0)
  {
    release_file_work_reference(temp_a0);
  }
  temp_a0_2 = *((s32 *) (((s8 *) arg0) + 4));
  if (temp_a0_2 != 0)
  {
    release_file_work_reference(temp_a0_2);
  }
  var_s1_2 = arg0;
  temp_a0_3 = (var_s1 = *((s32 *) (((s8 *) var_s1_2) + 8)));
  if (temp_a0_3 != 0)
  {
    release_file_work_reference(temp_a0_3);
  }
  var_s1 = 0;
  var_s0 = var_s1_2;
  do
  {
    temp_a0_4 = *((s32 *) (((s8 *) var_s0) + 0xC));
    if (temp_a0_4 != 0)
    {
      release_file_work_reference(temp_a0_4);
    }
    var_s0 += 4;
    var_s1 += 1;
  }
  while (var_s1 < 2);
  var_s0_2 = 0;
  var_s1_2 = var_s1_2;
  new_var = (s32 *) var_s1_2;
  do
  {
    temp_a0_5 = *((s32 *) (((s8 *) new_var) + 0x14));
    if (temp_a0_5 != 0)
    {
      release_file_work_reference(temp_a0_5);
    }
    var_s0_2 += 1;
    new_var += 1;
  }
  while (var_s0_2 < 2);
  temp_a0_6 = *((s32 *) (((s8 *) var_s1_2) + 0x38));
  if (temp_a0_6 != 0)
  {
    release_pool_block(temp_a0_6);
  }
  temp_a0_7 = *((s32 *) (((s8 *) var_s1_2) + 0x3C));
  if (temp_a0_7 != 0)
  {
    release_pool_block(temp_a0_7);
  }
  temp_a0_8 = *((s32 *) (((s8 *) var_s1_2) + 0x2084));
  if (temp_a0_8 != 0)
  {
    release_pool_block(temp_a0_8);
  }
  memset_001258f8(var_s1_2, 0, 0x20E0);
  var_s1_2 += 4;
}



