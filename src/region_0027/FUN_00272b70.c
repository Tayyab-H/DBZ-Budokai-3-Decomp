#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern s32 D_004707FC;
extern s32 D_00470800;

void FUN_00272b70(void)
{
  s32 var_s3;
  s32 var_s2;
  s32 *var_s1;
  s32 temp_a0;
  s32 var_s0;
  retire_tcb_records_by_masks(0x200, 8, 0);
  var_s3 = 0;
  var_s1 = &D_00470800;
  do
  {
    D_004707FC = *var_s1;
    var_s2 = 0;
    if (D_004707FC != 0)
    {
      var_s0 = 0;
      do
      {
        temp_a0 = *((s32 *) (D_004707FC + var_s0));
        if (temp_a0 != 0)
        {
          release_file_request(temp_a0, 0);
        }
        var_s2 += 1;
        var_s0 += 4;
      }
      while (var_s2 < 3);
      release_pool_block(D_004707FC);
      *var_s1 = 0;
    }
    var_s3 += 1;
    var_s1 += 1;
  }
  while (var_s3 < 2);
  var_s3 = 1;
}




