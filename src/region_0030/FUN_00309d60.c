#include "m2c_prelude.h"

M2C_UNK FUN_0027e7e0();
M2C_UNK FUN_0030d590();
u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046FAE0[];
extern u8 *D_0047098C;

void FUN_00309d60(void)
{
  u8 *temp_v0;
  M2C_UNK *new_var2;
  s8 *new_var;
  temp_v0 = allocate_pool_block(0x14, 0, new_var2 = &(*D_0046FAE0), 0x72);
  D_0047098C = temp_v0;
  new_var = (s8 *) temp_v0;
  *((s32 *) (new_var + 8)) = 0;
  *((s32 *) (new_var + 0)) = queue_file_read_by_id(0x10819, 0, 0);
  *((s32 *) (new_var + 4)) = queue_file_read_by_id(0x1081A, 0, 0);
  FUN_0027e7e0();
  FUN_0030d590();
}

