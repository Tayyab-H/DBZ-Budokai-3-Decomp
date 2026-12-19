#include "m2c_prelude.h"

M2C_UNK FUN_001f5b70();
void * get_context_record_by_index();
s32 get_resource_header_entry();
extern s32 D_0051CD0C[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24], gap at: 0x8. */
s32 FUN_00252f30(void *arg0, void *arg1)
{
  s8 *new_var;
  f32 temp_f20;
  s32 temp_s0;
  void *temp_s0_2;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_f20 = *((f32 *) (((s8 *) temp_v0) + 0));
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_s0_2 = get_context_record_by_index(*((s32 *) (((s8 *) temp_v0) + 0xC)), *((s32 *) (((s8 *) temp_v0) + 8)));
  *((s32 *) (((s8 *) (*((void **) (new_var = ((s8 *) temp_s0_2) + 0x10)))) + 0)) = get_resource_header_entry(D_0051CD0C[0], temp_s0);
  *((f32 *) (((s8 *) (*((void **) new_var))) + 4)) = temp_f20;
  FUN_001f5b70(temp_s0_2);
  return 1;
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 4));
}


