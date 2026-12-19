#include "m2c_prelude.h"

void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_0046F580[];
extern void *D_0047094C;

void FUN_002e84e0(void)
{
  void *temp_v0;
  D_0047094C = (temp_v0 = allocate_pool_block(8, 0, &D_0046F580, 0xEE));
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x10ABF, 0, 0);
}

