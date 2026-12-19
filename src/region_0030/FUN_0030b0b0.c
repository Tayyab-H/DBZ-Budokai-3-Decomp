#include "m2c_prelude.h"

M2C_UNK FUN_0027e7e0();
M2C_UNK FUN_0030d590();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern s32 D_0046FB60[];
extern void *D_00470990;

void FUN_0030b0b0(void)
{
  s8 *new_var;
  void *temp_v0;
  temp_v0 = allocate_pool_block(0x14, 0, D_0046FB60, 0x6B);
  new_var = (s8 *) temp_v0;
  D_00470990 = temp_v0;
  *((s32 *) (new_var + 0xC)) = 0;
  *((s32 *) (new_var + 0)) = queue_file_read_by_id(0x10819, 0, 0);
  *((s32 *) (new_var + 4)) = queue_file_read_by_id(0x1081A, 0, 0);
  FUN_0027e7e0();
  FUN_0030d590();
}

