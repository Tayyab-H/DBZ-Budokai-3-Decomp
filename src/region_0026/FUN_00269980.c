#include "m2c_prelude.h"

void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_0046B430[];
extern void *D_004707DC;

void FUN_00269980(void)
{
  void *temp_v0;
  temp_v0 = (D_004707DC = allocate_pool_block(0x14, 0, &D_0046B430, 0x84));
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x1083C, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x1083D, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
}

