#include "m2c_prelude.h"

s32 queue_file_read_path();
M2C_UNK set_character_resource_file_mode();
extern void FUN_002afce0();

s32 FUN_002afd80(void *arg0, void *arg1)
{
  s32 temp_s1;
  s32 temp_s0;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_s1 = *((s32 *) (((s8 *) temp_v0) + 8));
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 4));
  set_character_resource_file_mode(0);
  *((s32 *) (((s8 *) arg1) + 0)) = temp_s1;
  *((s32 *) (((s8 *) arg0) + 0x18)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x1C)) = queue_file_read_path((*((s32 *) (((s8 *) arg1) + 0x20))) + temp_s0, 0, 1);
  *((void **) (((s8 *) arg0) + 0x10)) = (void *) (&FUN_002afce0);
  return 3;
}

