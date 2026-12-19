#include "m2c_prelude.h"

void * allocate_pool_block();
s32 queue_file_read_by_id();
extern s32 D_0046F728[];
extern void *D_00470968;

void FUN_002f0640(void)
{
  void *temp_v0;
  temp_v0 = (D_00470968 = allocate_pool_block(0x10, 0, D_0046F728, 0x89));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x10815, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x10816, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = queue_file_read_by_id(0xF4F, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
}

