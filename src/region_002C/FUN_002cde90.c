#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_002cde90 (.L002CDF58). */

M2C_UNK FUN_001f5b50();
M2C_UNK FUN_002cdc20();
M2C_UNK FUN_002cddb0();
M2C_UNK background_noop_hook_1f6e50();
u8 * get_context_record_by_index();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_static_callback_records_for_active_context_range();
void unregister_callback_record_for_context_index(u32 active_context_selector, u32 record_index);
extern s32 D_0051CD20[];

void FUN_002cde90(void)
{
  u8 *temp_v0;
  u8 *temp_v0_2;
  register_ground_callback_records_for_active_context();
  register_static_callback_records_for_active_context_range();
  register_bg_callback_records_for_later_context_range();
  register_dynamic_callback_records_for_active_context();
  background_noop_hook_1f6e50();
  switch (*D_0051CD20)
  {
    case 0:
      register_global_callback_record_for_context_index(0);
      unregister_callback_record_for_context_index(4, 2);
      temp_v0 = get_context_record_by_index(3, 1);
      *((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_v0) + 0x10)))) + 0xE)) = 1;
      FUN_001f5b50(temp_v0, 1);
      temp_v0_2 = get_context_record_by_index(0, 0);
      *((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_v0_2) + 0x10)))) + 0xE)) = 2;
      FUN_001f5b50(temp_v0_2, 2);
      FUN_002cddb0();
      return;

    case 1:
      FUN_002cdc20(*D_0051CD20);
      break;

  }

}


