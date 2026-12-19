#include "m2c_prelude.h"

M2C_UNK FUN_00265700();
#include "selection_menu_task.h"
M2C_UNK FUN_002b5ef0();
M2C_UNK FUN_002c04b0();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();

void FUN_00265b40(u8 *arg0)
{
  f32 temp_f1;
  u8 *temp_a0;
  u8 *temp_s1;
  u8 *temp_v1;
  temp_v1 = *((u8 **) (((s8 *) arg0) + 0x34));
  temp_v1 = ((u8 **) (((s8 *) arg0) + 0x30))[1];
  temp_a0 = temp_v1;
  temp_f1 = (*((f32 *) (((s8 *) temp_a0) + 0x40))) - 0.05f;
  *((f32 *) (((s8 *) temp_a0) + 0x40)) = temp_f1;
  if (!(temp_f1 <= 0.0f))
  {
    FUN_00265800((SelectionMenuState *)temp_a0);
    return;
  }
  temp_v1 = *((u8 **) (((s8 *) arg0) + 0x30));
  *((u16 *) (((s8 *) temp_v1) + 0x18)) = (u16) ((*((u16 *) (((s8 *) temp_v1) + 0x18))) & 0xFFFE);
  temp_s1 = *((u8 **) (((s8 *) arg0) + 0x34));
  FUN_00265700(temp_s1);
  FUN_002c04b0(*((s32 *) (((s8 *) temp_s1) + 0x4C)));
  release_pool_block(temp_s1);
  FUN_002b5ef0();
  retire_tcb_record(arg0);
}
