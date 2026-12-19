#include "m2c_prelude.h"

s32 * allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
extern M2C_UNK D_0046F3C8[];
extern s32 *D_00470938;

void FUN_002e0d40(void)
{
  s32 *temp_s0;
  if (D_00470938 != ((void *) 0))
  {
    release_pool_block(D_00470938);
    D_00470938 = (void *) 0;
  }
  D_00470938 = allocate_pool_block(0x1C, 0, &D_0046F3C8, 0x74A);
  memset_001258f8(D_00470938, 0, 0x1C);
  temp_s0 = D_00470938;
  *((s32 *) (((s8 *) temp_s0) + 0)) = queue_file_read_by_id(0x10803, 0, 0);
  *((s32 *) (((s8 *) D_00470938) + 8)) = 1;
}


