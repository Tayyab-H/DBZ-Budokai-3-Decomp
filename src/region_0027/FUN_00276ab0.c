#include "m2c_prelude.h"

M2C_UNK FUN_00284890();
M2C_UNK FUN_002c04b0();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern void *D_00470808;

void FUN_00276ab0(void)
{
  s32 temp_a0;
  s32 new_var[2];
  *((s32 *) (((s8 *) (*((void **) (((s8 *) D_00470808) + 0x24)))) + 0x34)) = 0;
  FUN_002c04b0(*((void **) (((s8 *) D_00470808) + 0x24)));
  retire_tcb_records_by_masks(0x200, 4, 0);
  new_var[0] = 0;
  new_var[1] = 0;
  do
  {
    temp_a0 = *((s32 *) (((u8 *) D_00470808) + new_var[1]));
    if (temp_a0 != 0)
    {
      release_file_request(temp_a0, 0);
    }
    new_var[0] += 1;
    new_var[1] += 4;
  }
  while (new_var[0] < 4);
  release_pool_block(D_00470808);
  D_00470808 = (void *) 0;
  D_00470808 = (void *) 0;
  FUN_00284890();
}




