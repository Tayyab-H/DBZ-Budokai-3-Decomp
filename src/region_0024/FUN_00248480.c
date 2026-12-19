#include "m2c_prelude.h"

M2C_UNK FUN_001f5b10();
M2C_UNK FUN_00247ff0();
M2C_UNK FUN_002cdc20();
M2C_UNK background_noop_hook_1f6e50();
u8 * get_context_record_by_index();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_lens_flare_callback_record();
M2C_UNK register_static_callback_records_for_active_context_range();
M2C_UNK unregister_callback_record_by_word_10();
extern s32 D_00470734;
extern s32 D_0051CD20[];

void FUN_00248480(void)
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
      D_00470734 = 0;
      unregister_callback_record_by_word_10(get_context_record_by_index(4, 3));
      FUN_001f5b10(*((s32 *) (((s8 *) get_context_record_by_index(1, 0)) + 4)), 0);
      FUN_001f5b10(*((s32 *) (((s8 *) get_context_record_by_index(3, 2)) + 4)), 0);
      D_00470734 = 0;
      FUN_00247ff0();
      return;

    case 1:
      FUN_002cdc20(*D_0051CD20);

  }

  return;
}

