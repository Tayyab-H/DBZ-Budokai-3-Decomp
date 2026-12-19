#include "m2c_prelude.h"

u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046EC18[];
extern u8 *D_00470908;

void FUN_002b6140(void)
{
  u8 *temp_v0;
  if (D_00470908 != ((u8 *) 0))
  {
    *((s32 *) (((s8 *) D_00470908) + 8)) = (s32) ((*((s32 *) (((s8 *) D_00470908) + 8))) + 1);
    return;
    *((s32 *) (((s8 *) temp_v0) + 0x18)) = 0;
  }
  temp_v0 = (D_00470908 = allocate_pool_block(0x60, 0, &(*D_0046EC18), 0xA4));
  *((s32 *) (((s8 *) temp_v0) + 0)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = queue_file_read_by_id(0x10828, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = queue_file_read_by_id(0x10829, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x18)) = 0;
}



