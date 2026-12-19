#include "m2c_prelude.h"

M2C_UNK FUN_002b6140();
u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046B780[];
extern u8 *D_0047081C;

void FUN_00282c10(s32 side)
{
  u8 *temp_v0;
  (void)side;
  if (D_0047081C != ((u8 *) 0))
  {
    *((s32 *) (((s8 *) D_0047081C) + 0x10)) = (s32) ((*((s32 *) (((s8 *) D_0047081C) + 0x10))) + 1);
    return;
  }
  temp_v0 = (D_0047081C = allocate_pool_block(0x14, 0, &(*D_0046B780), 0x67));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x10822, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x10823, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 1;
  FUN_002b6140();
}

