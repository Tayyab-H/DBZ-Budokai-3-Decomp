#include "m2c_prelude.h"

M2C_UNK FUN_001f5b10();
M2C_UNK FUN_002cdc20();
M2C_UNK background_noop_hook_1f6e50();
u8 * get_context_record_by_index();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_static_callback_records_for_active_context_range();
void unregister_callback_record_for_context_index(u32 active_context_selector, u32 record_index);
extern s32 D_0051CD20[];

void FUN_002cf0e0(void)
{
  register_ground_callback_records_for_active_context();
  register_static_callback_records_for_active_context_range();
  register_bg_callback_records_for_later_context_range();
  register_dynamic_callback_records_for_active_context();
  background_noop_hook_1f6e50();
  switch (*D_0051CD20)
  {
    case 0:
      FUN_001f5b10(*((s32 *) (((s8 *) get_context_record_by_index(3, 1)) + 4)), 0);
      unregister_callback_record_for_context_index(4, 3);
      register_global_callback_record_for_context_index(2);
      return;

    return;
    case 1:
      FUN_002cdc20();

  }

}

