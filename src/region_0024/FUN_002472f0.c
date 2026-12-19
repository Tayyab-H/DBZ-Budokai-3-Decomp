#include "m2c_prelude.h"

M2C_UNK FUN_00244cc0();
M2C_UNK FUN_00248c70();
M2C_UNK FUN_00252b10();
M2C_UNK FUN_0025be30();
M2C_UNK FUN_002ca440();
M2C_UNK memset_001258f8();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern u8 *D_0046FE4C;
extern M2C_UNK D_0058CAA0[];

void FUN_002472f0(void)
{
  s32 temp_a0;
  s32 *new_var;
  s32 temp_a0_2;
  s32 var_s0_2;
  s32 var_s1;
  s32 var_s0;
  if ((*((s32 *) (((s8 *) D_0046FE4C) + 0x9A0))) != 0)
  {
    release_file_work_reference(*((s32 *) (((s8 *) D_0046FE4C) + 0x99C)));
    *((s32 *) (((s8 *) D_0046FE4C) + 0x99C)) = 0;
    *((s32 *) (((s8 *) D_0046FE4C) + 0x9A0)) = 0;
  }
  else
  {
    temp_a0 = *((s32 *) (((s8 *) D_0046FE4C) + 0x99C));
    if (temp_a0 != 0)
    {
      release_file_request(temp_a0, 0);
      new_var = (s32 *) (((s8 *) D_0046FE4C) + 0x99C);
      *new_var = 0;
    }
  }
  var_s1 = 0;
  var_s0 = 0;
  do
  {
    temp_a0_2 = *((s32 *) (((s8 *) (((u8 *) D_0046FE4C) + var_s0)) + 0x95C));
    if (temp_a0_2 != 0)
    {
      release_pool_block(temp_a0_2);
    }
    var_s1 += 1;
    *((s32 *) (((s8 *) (((u8 *) D_0046FE4C) + var_s0)) + 0x95C)) = 0;
    var_s0 += 4;
  }
  while (var_s1 < 0x10);
  var_s0_2 = 0;
  var_s1 = 0;
  do
  {
    FUN_00244cc0(var_s0_2, 0);
    FUN_00244cc0(var_s0_2, 1);
    var_s0_2 += 1;
  }
  while (var_s0_2 < 2);
  memset_001258f8(new_var = &(*D_0058CAA0), 0, 0x9B0);
  FUN_00248c70();
  FUN_00252b10();
  var_s1 = 0;
  FUN_0025be30();
  FUN_002ca440();
}




