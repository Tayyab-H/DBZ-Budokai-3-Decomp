#include "m2c_prelude.h"

M2C_UNK FUN_002b6140();
u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046F460[];
extern u8 *D_00470940;

void FUN_002e3500(void)
{
  u8 *temp_v0;
  if (D_00470940 != ((u8 *) 0))
  {
    *((s16 *) (((s8 *) D_00470940) + 0x10)) = (s16) ((*((s16 *) (((s8 *) D_00470940) + 0x10))) + 1);
    return;
  }
  temp_v0 = (D_00470940 = allocate_pool_block(0x14, 0, &(*D_0046F460), 0x5F));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x10822, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x10823, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s16 *) (((s8 *) temp_v0) + 0x10)) = 1;
  FUN_002b6140();
}

