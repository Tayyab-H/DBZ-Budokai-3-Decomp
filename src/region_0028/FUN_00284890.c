#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern u8 *D_00470824;
extern s32 D_00470828;

void FUN_00284890(void)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 var_s1;
  s32 temp_v1;
  s32 var_s0;
  temp_v1 = (D_00470828 = D_00470828 - 1);
  if (temp_v1 <= 0)
  {
    if (D_00470828 < 0)
    {
      D_00470828 = 0;
      return;
    }
    retire_tcb_record(*((s32 *) (((s8 *) D_00470824) + 0x38)));
    var_s1 = 0;
    var_s0 = 0;
    do
    {
      temp_a0 = *((s32 *) (((s8 *) (D_00470824 + var_s0)) + 0x20));
      if (temp_a0 != 0)
      {
        ;
        release_file_request(temp_a0, 0);
        var_s0 = var_s0;
      }
      temp_a0_2 = *((s32 *) (((s8 *) (D_00470824 + var_s0)) + 0x28));
      if (temp_a0_2 != 0)
      {
        release_file_work_reference(temp_a0_2);
        var_s0 = var_s0;
      }
      var_s1 += 1;
      var_s0 += 4;
    }
    while (var_s1 < 2);
    release_pool_block(D_00470824);
    D_00470824 = (void *) 0;
  }
}





