#include "m2c_prelude.h"

M2C_UNK FUN_001f5b70();
M2C_UNK background_noop_hook_1f6e50();
u8 * get_context_record_by_index();
s32 get_resource_header_entry();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_lens_flare_callback_record();
M2C_UNK register_static_callback_records_for_active_context_range();
extern s32 D_0051CD0C[];
extern s32 D_0051CD20[];

void FUN_00248360(void)
{
  s32 new_var;
  s32 temp_s0;
  u8 *temp_a1;
  unsigned long long new_var2;
  u8 *temp_s0_2;
  register_ground_callback_records_for_active_context();
  register_static_callback_records_for_active_context_range();
  register_bg_callback_records_for_later_context_range();
  register_dynamic_callback_records_for_active_context();
  background_noop_hook_1f6e50();
  register_lens_flare_callback_record();
  temp_s0 = *D_0051CD0C;
  switch (*D_0051CD20) {
  case 0:
    break;
  default:
    return;
  }
  temp_s0_2 = get_context_record_by_index(3, 1);
  new_var = get_resource_header_entry(temp_s0, 0x27F);
  temp_a1 = *((u8 **) (((s8 *) temp_s0_2) + 0x10));
  *((s32 *) (((s8 *) temp_a1) + 0)) = new_var;
  *((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0_2) + 0x10)))) + 0xE)) = 1;
  FUN_001f5b70(temp_s0_2, temp_a1);
  register_global_callback_record_for_context_index(0);
}


