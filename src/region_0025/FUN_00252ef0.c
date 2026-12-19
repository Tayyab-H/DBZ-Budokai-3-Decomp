#include "m2c_prelude.h"

M2C_UNK FUN_001f5b10();
void * get_context_record_by_index();

s32 FUN_00252ef0(void *arg0, void *arg1)
{
  s32 temp_s0;
  void *new_var;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 0));
  new_var = get_context_record_by_index(*((s32 *) (((s8 *) temp_v0) + 8)), *((s32 *) (((s8 *) temp_v0) + 4)));
  FUN_001f5b10(*((s32 *) (((s8 *) new_var) + 4)), temp_s0);
  return 1;
}

