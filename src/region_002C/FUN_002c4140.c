#include "m2c_prelude.h"

M2C_UNK FUN_002b6140();
u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046EF40[];
extern u8 *D_00470914;

void FUN_002c4140(void)
{
  u8 *temp_v0;
  D_00470914 = (temp_v0 = allocate_pool_block(0xC, 0, &(*D_0046EF40), 0xB4));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x10836, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x10837, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  FUN_002b6140();
}


