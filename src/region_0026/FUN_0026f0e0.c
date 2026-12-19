#include "m2c_prelude.h"

M2C_UNK FUN_0027e070();
M2C_UNK FUN_0027e120();
M2C_UNK FUN_002b5210();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern void *D_004707F4;

void FUN_0026f0e0(void)
{
  s32 temp_a0;
  s32 var_s1;
  s32 var_s0;
  FUN_0027e120(*((s32 *) (((s8 *) D_004707F4) + 0x14)));
  FUN_0027e070();
  FUN_002b5210();
  retire_tcb_record(*((s32 *) (((s8 *) D_004707F4) + 0x10)));
  var_s1 = 0;
  var_s0 = 0;
  do
  {
    temp_a0 = *((s32 *) (((u8 *) D_004707F4) + var_s0));
    if (temp_a0 != 0)
    {
      release_file_request(temp_a0, 0);
    }
    var_s0 += 4;
    var_s1 += 1;
  }
  while (var_s1 < 2);
  release_pool_block(D_004707F4);
  D_004707F4 = (void *) 0;
}



