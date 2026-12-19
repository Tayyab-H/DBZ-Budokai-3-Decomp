#include "m2c_prelude.h"

M2C_UNK FUN_00242490();
M2C_UNK clear_async_read_runtime_config();
M2C_UNK memset_001258f8();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern u8 *D_0046FE44;
extern u8 *D_0046FE48;
extern M2C_UNK D_0058C5B0[];
extern M2C_UNK D_0058C6C0[];

void FUN_00243f20(void)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 var_s0_2;
  s32 var_s1;
  s32 temp_a0_3;
  if ((*((s32 *) (((s8 *) D_0046FE48) + 0x3CC))) != 0)
  {
    release_file_work_reference(*((s32 *) (((s8 *) D_0046FE48) + 0x3C8)));
    *((s32 *) (((s8 *) D_0046FE48) + 0x3C8)) = 0;
    *((s32 *) (((s8 *) D_0046FE48) + 0x3CC)) = 0;
  }
  else
  {
    temp_a0 = *((s32 *) (((s8 *) D_0046FE48) + 0x3C8));
    if (temp_a0 != 0)
    {
      release_file_request(temp_a0, 0);
      *((s32 *) (((s8 *) D_0046FE48) + 0x3C8)) = 0;
    }
  }
  var_s1 = 0;
  temp_a0 = 0;
  do
  {
    temp_a0_2 = *((s32 *) (((s8 *) (D_0046FE48 + temp_a0)) + 0x388));
    if (temp_a0_2 != 0)
    {
      release_pool_block(temp_a0_2);
    }
    var_s1 += 1;
    *((s32 *) (((s8 *) (D_0046FE48 + temp_a0)) + 0x388)) = 0;
    temp_a0 += 4;
  }
  while (var_s1 < 0x10);
  var_s0_2 = 0;
  if (0 < (*((s16 *) (((s8 *) D_0046FE44) + 0x102))))
  {
    do
    {
      FUN_00242490(var_s0_2);
      var_s0_2 += 1;
    }
    while (var_s0_2 < (*((s16 *) (((s8 *) D_0046FE44) + 0x102))));
  }
  clear_async_read_runtime_config();
  memset_001258f8(&(*D_0058C6C0), 0, 0x3D4);
  memset_001258f8(&(*D_0058C5B0), 0, 0x110);
}

