#include "m2c_prelude.h"

u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046B8D8[];
extern u8 *D_0047082C;

void FUN_00288000(void)
{
  M2C_UNK *new_var;
  u8 *temp_v0;
  temp_v0 = (D_0047082C = allocate_pool_block(0x18, 0, new_var = &(*D_0046B8D8), 0xF6));
  *((s32 *) (((s8 *) temp_v0) + 8)) = queue_file_read_by_id(0xF53, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = queue_file_read_by_id(0xF54, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = queue_file_read_by_id(0xF52, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x10830, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x10831, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
}

