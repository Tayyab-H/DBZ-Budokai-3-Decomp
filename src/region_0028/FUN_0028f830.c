#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern s32 D_004708A4;

void FUN_0028f830(void)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 new_var[2];
  s32 var_s1;
  var_s1 = 0;
  new_var[1] = 0;
  do
  {
    temp_a0 = *((s32 *) (D_004708A4 + new_var[1]));
    if (temp_a0 != 0)
    {
      release_file_request(temp_a0, 0);
    }
    temp_a0_2 = *((s32 *) (((s8 *) (D_004708A4 + new_var[1])) + 0xF0));
    if (temp_a0_2 != 0)
    {
      release_file_work_reference(temp_a0_2);
    }
    var_s1 += 1;
    new_var[1] += 4;
  }
  while (var_s1 < 0x3C);
  new_var[1] = 0;
  var_s1 = 0;
  do
  {
    new_var[0] = *((s32 *) (((s8 *) (D_004708A4 + var_s1)) + 0x230));
    if (new_var[0] != 0)
    {
      release_pool_block(new_var[0]);
    }
    new_var[1] += 1;
    var_s1 += 4;
  }
  while (new_var[1] < 0x11);
  new_var[1] = 0;
  var_s1 = 0;
  do
  {
    new_var[0] = *((s32 *) (((s8 *) (D_004708A4 + var_s1)) + 0x320));
    if (new_var[0] != 0)
    {
      release_pool_block(new_var[0]);
    }
    new_var[1] += 1;
    var_s1 += 4;
  }
  while (new_var[1] < 0xD);
  release_pool_block(D_004708A4);
  D_004708A4 = 0;
}



