#include "m2c_prelude.h"

M2C_UNK FUN_002b6140();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046ED80[];
extern void *D_0047090C;

void FUN_002b9850(void)
{
  void *temp_v0;
  D_0047090C = (temp_v0 = allocate_pool_block(0x14, 0, D_0046ED80, 0xB0));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x1082C, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x1082D, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
  FUN_002b6140();
}


