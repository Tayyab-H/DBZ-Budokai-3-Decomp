#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046FC00[];
extern u8 *D_00470998;
extern void FUN_0030eda0();

void FUN_0030eff0(u8 *arg0)
{
  void (*var_v1)();
  s16 temp_v1;
  u8 *temp_v0;
  u8 *temp_v0_2;
  temp_v1 = *((s16 *) (((s8 *) arg0) + 0x34));
  temp_v0_2 = ((s8 *) arg0) + 0x30;
  if (temp_v1 == 0)
  {
    *((s16 *) (((s8 *) temp_v0_2) + 4)) = (s16) (temp_v1 + 1);
    return;
  }
  temp_v0_2 = (D_00470998 = allocate_pool_block(0xC, 0, &(*D_0046FC00), 0xD4));
  temp_v0 = temp_v0_2;
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x1082E, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x1082F, 0, 0);
  *((u8 **) (((s8 *) temp_v0) + 8)) = arg0;
  temp_v0_2 = allocate_pool_block(0x20, 0, &(*D_0046FC00), 0xE3);
  *((u8 **) (((s8 *) arg0) + 0x30)) = temp_v0_2;
  memset_001258f8(temp_v0_2, 0, 0x20);
  var_v1 = &FUN_0030eda0;
  if ((&FUN_0030eda0) == ((u8 *) 0))
  {
    var_v1 = (u8 *) 0;
  }
  *((u8 **) (((s8 *) arg0) + 0x1C)) = (u8 *) var_v1;
}


