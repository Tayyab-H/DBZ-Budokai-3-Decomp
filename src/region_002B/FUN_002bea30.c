#include "m2c_prelude.h"

M2C_UNK FUN_00209450();
M2C_UNK memset_001258f8();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern u8 *D_0047011C;
extern M2C_UNK D_005BCF80[];

void FUN_002bea30(void)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 var_s1;
  s32 var_s0;
  if ((*((s32 *) (((s8 *) D_0047011C) + 0x2D8))) != 0)
  {
    release_file_work_reference(*((s32 *) (((s8 *) D_0047011C) + 0x2D4)));
    *((s32 *) (((s8 *) D_0047011C) + 0x2D4)) = 0;
    *((s32 *) (((s8 *) D_0047011C) + 0x2D8)) = 0;
  }
  else
  {
    temp_a0 = *((s32 *) (((s8 *) D_0047011C) + 0x2D4));
    if (temp_a0 != 0)
    {
      release_file_request(temp_a0, 0);
      *((s32 *) (((s8 *) D_0047011C) + 0x2D4)) = 0;
    }
  }
  var_s1 = 0;
  var_s0 = 0;
  do
  {
    temp_a0_2 = *((s32 *) (((s8 *) (D_0047011C + var_s0)) + 0x254));
    if (temp_a0_2 != 0)
    {
      release_pool_block(temp_a0_2);
    }
    var_s1 += 1;
    *((s32 *) (((s8 *) (D_0047011C + var_s0)) + 0x254)) = 0;
    var_s0 += 4;
  }
  while (var_s1 < 0x20);
  FUN_00209450(0x400008, 1);
  FUN_00209450(0x400010, 1);
  FUN_00209450(0x400020, 1);
  FUN_00209450(0x400040, 1);
  FUN_00209450(0x400080, 1);
  memset_001258f8(&(*D_005BCF80), 0, 0x2E0);
}

