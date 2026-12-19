#include "m2c_prelude.h"

M2C_UNK FUN_002b6140();
M2C_UNK FUN_002f27b0();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_0046F550[];
extern void *D_00470948;

void FUN_002e6b50(void)
{
  void *temp_v0;
  temp_v0 = (D_00470948 = allocate_pool_block(0x14, 0, &D_0046F550, 0xEE));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x1081B, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x1081C, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
  FUN_002f27b0();
  FUN_002b6140();
}


