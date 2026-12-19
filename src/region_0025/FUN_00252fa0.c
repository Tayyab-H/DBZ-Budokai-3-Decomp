#include "m2c_prelude.h"

M2C_UNK FUN_001f5b90();
void * get_context_record_by_index();

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24], gap at: 0x8. */
s32 FUN_00252fa0(void *arg0, void *arg1)
{
  f32 temp_f20;
  f32 new_var;
  s32 temp_s0;
  void *temp_v0;
  void *temp_v0_2;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = *((f32 *) (((s8 *) temp_v0) + 0));
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_f20 = new_var;
  temp_v0_2 = get_context_record_by_index(*((s32 *) (((s8 *) temp_v0) + 0xC)), *((s32 *) (((s8 *) temp_v0) + 8)));
  *((s32 *) (((s8 *) (*((void **) (((s8 *) temp_v0_2) + 0xC)))) + 0x10)) = temp_s0;
  *((f32 *) (((s8 *) (*((void **) (((s8 *) temp_v0_2) + 0xC)))) + 4)) = temp_f20;
  FUN_001f5b90(temp_v0_2);
  return 1;
}

