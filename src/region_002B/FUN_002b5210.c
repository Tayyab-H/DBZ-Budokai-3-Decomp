#include "m2c_prelude.h"

M2C_UNK FUN_002b5ef0();
M2C_UNK cleanup_scene_runtime_mode_task();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern u8 *D_00470900;
extern s32 D_00470904;

void FUN_002b5210(void)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 var_s1;
  s32 var_s2;
  s32 var_s0;
  u8 *temp_v0;
  var_s0 = D_00470904 - 1;
  var_s2 = var_s0;
  D_00470904 = var_s2;
  if (var_s2 <= 0)
  {
    cleanup_scene_runtime_mode_task();
    FUN_002b5ef0();
    retire_tcb_records_by_masks(0x200, 0x400, 0);
    var_s1 = 0;
    var_s0 = 0;
    do
    {
      temp_a0 = *((s32 *) (D_00470900 + var_s0));
      if (temp_a0 != 0)
      {
        release_file_request(temp_a0, 0);
      }
      temp_a0_2 = *((s32 *) ((D_00470900 + var_s0) + 8));
      if (temp_a0_2 != 0)
      {
        release_file_work_reference(temp_a0_2);
      }
      var_s1 += 1;
      var_s0 += 4;
    }
    while (var_s1 < 2);
    var_s2 = 0;
    var_s0 = 0;
    do
    {
      temp_v0 = (D_00470900 + var_s0) + 0x48;
      temp_a0_3 = *((s32 *) temp_v0);
      if (temp_a0_3 != 0)
      {
        release_file_request(temp_a0_3, 0);
      }
      temp_a0_4 = *((s32 *) (temp_v0 + 4));
      if (temp_a0_4 != 0)
      {
        release_file_work_reference(temp_a0_4);
      }
      var_s2 += 1;
      var_s0 += 0x1C8;
    }
    while (var_s2 < 2);
    release_pool_block(D_00470900);
    D_00470900 = 0;
  }
}

