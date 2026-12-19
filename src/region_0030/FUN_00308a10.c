#include "m2c_prelude.h"

M2C_UNK FUN_0027e7e0();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_0046FA70[];
extern void *D_00470988;

void FUN_00308a10(void)
{
  void *temp_v0;
  temp_v0 = (D_00470988 = allocate_pool_block(0x14, 0,&D_0046FA70, 0x71));
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x10819, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x1081A, 0, 0);
  FUN_0027e7e0();
}

