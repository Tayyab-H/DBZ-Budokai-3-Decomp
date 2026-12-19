#include "m2c_prelude.h"

M2C_UNK FUN_0027e7e0();
M2C_UNK FUN_003105b0();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern s32 D_0046B730[];
extern void *D_00470818;

void FUN_00280690(void)
{
  s8 *new_var;
  void *temp_v0;
  temp_v0 = allocate_pool_block(0x1C, 0, D_0046B730, 0x70);
  new_var = (s8 *) temp_v0;
  D_00470818 = temp_v0;
  *((s32 *) (new_var + 0x14)) = 0;
  *((s32 *) (new_var + 0)) = queue_file_read_by_id(0x1083E, 0, 0);
  *((s32 *) (new_var + 4)) = queue_file_read_by_id(0x1083F, 0, 0);
  *((s32 *) (new_var + 8)) = 0;
  *((s32 *) (new_var + 0xC)) = 0;
  *((s32 *) (new_var + 0x10)) = 0;
  *((s32 *) (new_var + 0x14)) = 0;
  *((s32 *) (new_var + 0x18)) = 0;
  FUN_003105b0();
  FUN_0027e7e0();
  FUN_0027e7e0();
}

