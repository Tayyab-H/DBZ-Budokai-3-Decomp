#include "m2c_prelude.h"

void FUN_001f3fe0(void *, s32, s32, s32, f32);
s32 find_motion_factory_entry(s32, s32);
void * get_context_record_by_index(s32, s32);

s32 FUN_00252d50(void *arg0, void *arg1)
{
  f32 temp_f20;
  s32 temp_s1;
  s32 temp_s0;
  s32 temp_s2;
  void *temp_a2;
  void *temp_v0;
  temp_a2 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_f20 = *((f32 *) (((s8 *) temp_a2) + 4));
  temp_s1 = *((s32 *) (((s8 *) temp_a2) + 0));
  temp_s0 = *((s32 *) (((s8 *) temp_a2) + 8));
  temp_s2 = (*((s32 *) (((s8 *) arg1) + 0x20))) + (*((s32 *) (((s8 *) temp_a2) + 0xC)));
  temp_v0 = get_context_record_by_index(*((s32 *) (((s8 *) temp_a2) + 0x14)), *((s32 *) (((s8 *) temp_a2) + 0x10)));
  FUN_001f3fe0(temp_v0, find_motion_factory_entry(*(*((s32 **) (((s8 *) (*(*((void ***) (((s8 *) temp_v0) + 4))))) + 0x1C))), temp_s2), temp_s0, temp_s1, temp_f20);
  return 1;
}
