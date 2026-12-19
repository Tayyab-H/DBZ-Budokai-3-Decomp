#include "m2c_prelude.h"

M2C_UNK FUN_002b6140();
u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046F748[];
extern u8 *D_0047096C;

void FUN_002f27b0(void)
{
  u8 *temp_v0;
  if (D_0047096C != ((u8 *) 0))
  {
    *((s16 *) (((s8 *) D_0047096C) + 0x1C)) = (s16) ((*((s16 *) (((s8 *) D_0047096C) + 0x1C))) + 1);
    return;
  }
  D_0047096C = (temp_v0 = allocate_pool_block(0x20, 0, &(*D_0046F748), 0x83));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x10824, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x10825, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = queue_file_read_by_id(0x107FD, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x18)) = 0;
  *((s16 *) (((s8 *) temp_v0) + 0x1C)) = 1;
  FUN_002b6140();
}

