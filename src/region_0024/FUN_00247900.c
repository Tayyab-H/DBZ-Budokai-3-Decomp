#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_00247900 (.L002479A0). */

M2C_UNK FUN_001f5b10();
M2C_UNK FUN_00247820();
M2C_UNK FUN_002cdc20();
M2C_UNK background_noop_hook_1f6e50();
u8 * get_context_record_by_index();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_lens_flare_callback_record();
M2C_UNK register_static_callback_records_for_active_context_range();
extern s32 D_0051CD20[];

void FUN_00247900(void)
{
  u8 *temp_v0;
  register_ground_callback_records_for_active_context();
  register_static_callback_records_for_active_context_range();
  register_bg_callback_records_for_later_context_range();
  register_dynamic_callback_records_for_active_context();
  background_noop_hook_1f6e50();
  switch (*D_0051CD20)
  {
    case 0:
      register_lens_flare_callback_record(*D_0051CD20);
      temp_v0 = get_context_record_by_index(0, 0);
      FUN_001f5b10(*((s32 *) (((s8 *) temp_v0) + 4)), 0);
      register_global_callback_record(temp_v0);
      FUN_00247820();
      return;

    return;
    case 1:
      FUN_002cdc20(*D_0051CD20);

  }

}

