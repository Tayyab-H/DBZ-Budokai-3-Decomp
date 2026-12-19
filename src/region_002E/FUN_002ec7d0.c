#include "m2c_prelude.h"

M2C_UNK FUN_0027e7e0();
M2C_UNK FUN_003105b0();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_0046F6A8[];
extern void *D_0047095C;

void FUN_002ec7d0(void)
{
  void *temp_v0;
  s8 *new_var;
  temp_v0 = allocate_pool_block(0xC, 0, D_0046F6A8, 0x6E);
  D_0047095C = temp_v0;
  new_var = (s8 *) temp_v0;
  *((s32 *) (new_var + 8)) = 0;
  *((s32 *) (new_var + 0)) = queue_file_read_by_id(0x10819, 0, 0);
  *((s32 *) (new_var + 4)) = queue_file_read_by_id(0x1081A, 0, 0);
  FUN_003105b0();
  FUN_0027e7e0();
}

