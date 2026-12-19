#include "m2c_prelude.h"

M2C_UNK FUN_002c04b0();
M2C_UNK cleanup_scene_runtime_mode_task();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern void *D_0047080C;

void FUN_0027a2d0(void)
{
  s32 temp_a0;
  s32 new_var[2];
  *((s32 *) (((s8 *) (*((void **) (((s8 *) D_0047080C) + 0x24)))) + 0x34)) = 0;
  FUN_002c04b0(*((void **) (((s8 *) D_0047080C) + 0x24)));
  cleanup_scene_runtime_mode_task();
  retire_tcb_records_by_masks(0x200, 0x10, 0);
  new_var[1] = 0;
  new_var[0] = 0;
  do
  {
    temp_a0 = *((s32 *) (((u8 *) D_0047080C) + new_var[0]));
    if (temp_a0 != 0)
    {
      release_file_request(temp_a0, 0);
    }
    new_var[1] += 1;
    new_var[0] += 4;
  }
  while (new_var[1] < 4);
  release_pool_block(D_0047080C);
  D_0047080C = (void *) 0;
  D_0047080C = (void *) 0;
}



