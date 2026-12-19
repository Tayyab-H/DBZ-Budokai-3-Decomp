#include "m2c_prelude.h"

M2C_UNK background_noop_hook_1f6e50();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_lens_flare_callback_record();
M2C_UNK register_static_callback_records_for_active_context_range();
extern s32 D_0051CD20[];

void FUN_002cd8f0(void)
{
  register_ground_callback_records_for_active_context();
  register_static_callback_records_for_active_context_range();
  register_bg_callback_records_for_later_context_range();
  register_dynamic_callback_records_for_active_context();
  background_noop_hook_1f6e50();
  register_lens_flare_callback_record();
  switch (*D_0051CD20)
  {
    case 0:
      register_global_callback_record_for_context_index(0);
      break;
  }
}




