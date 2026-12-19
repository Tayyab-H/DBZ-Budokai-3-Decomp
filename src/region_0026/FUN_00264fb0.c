#include "m2c_prelude.h"

void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_0046B3A0[];
extern void *D_004707D4;

void FUN_00264fb0(void)
{
  void *temp_v0;
  D_004707D4 = (temp_v0 = allocate_pool_block(0xC, 0, D_0046B3A0, 0x68));
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x10832, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x10833, 0, 0);
}


