#include "m2c_prelude.h"

u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046FC30[];
extern u8 *D_0047099C;

void FUN_003103b0(void)
{
  u8 *temp_v0;
  if (D_0047099C != ((u8 *) 0))
  {
    *((s8 *) (((s8 *) D_0047099C) + 0x10)) = (s8) ((*((s8 *) (((s8 *) D_0047099C) + 0x10))) + 1);
    return;
  }
  temp_v0 = (D_0047099C = allocate_pool_block(0x14, 0, &(*D_0046FC30), 0x63));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x107D8, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x107D9, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s8 *) (((s8 *) temp_v0) + 0x10)) = 1;
}

