#include "m2c_prelude.h"

M2C_UNK FUN_002b6140();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_0046B410[];
extern void *D_004707D8;

void FUN_00267d60(void)
{
  void *temp_v0;
  s8 *new_var;
  temp_v0 = allocate_pool_block(0x14, 0, D_0046B410, 0xAF);
  D_004707D8 = temp_v0;
  new_var = (s8 *) temp_v0;
  *((s32 *) (new_var + 0x10)) = 0;
  *((s32 *) (new_var + 0)) = queue_file_read_by_id(0x10826, 0, 0);
  *((s32 *) (new_var + 4)) = queue_file_read_by_id(0x10827, 0, 0);
  *((s32 *) (new_var + 8)) = queue_file_read_by_id(0xF50, 0, 0);
  *((s32 *) (new_var + 0xC)) = queue_file_read_by_id(0xF51, 0, 0);
  FUN_002b6140();
}

