#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_002cec50 (.L002CED50). */

M2C_UNK FUN_001f5b10();
M2C_UNK FUN_001f5b70();
M2C_UNK FUN_002cea60();
M2C_UNK background_noop_hook_1f6e50();
void * get_context_record_by_index();
s32 get_resource_header_entry();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_lens_flare_callback_record();
M2C_UNK register_static_callback_records_for_active_context_range();
M2C_UNK unregister_callback_record_by_word_10();
extern s32 D_0051CD0C[];
extern s32 D_0051CD20[];

void FUN_002cec50(void)
{
  s32 temp_s0;
  s8 *new_var;
  void *temp_v0;
  s32 new_var2;
  s32 new_var4;
  int new_var3;
  register_ground_callback_records_for_active_context();
  register_static_callback_records_for_active_context_range();
  register_bg_callback_records_for_later_context_range();
  register_dynamic_callback_records_for_active_context();
  background_noop_hook_1f6e50();
  register_lens_flare_callback_record();
  temp_s0 = *D_0051CD0C;
  new_var2 = *D_0051CD20;
  switch (new_var2)
  {
    case 0:
      unregister_callback_record_by_word_10(get_context_record_by_index(4, 3));
      FUN_001f5b10(*((s32 *) (((s8 *) get_context_record_by_index(3, 2)) + 4)), 0);
      FUN_001f5b10(*((s32 *) (((s8 *) get_context_record_by_index(1, 0)) + 4)), 0);
      return;

    case 1:
      temp_v0 = get_context_record_by_index(3, 1);
      new_var = (s8 *) temp_v0;
      *((s16 *) (((s8 *) (*((s32 **) (new_var + 0x10)))) + 0xE)) = 1;
      *(*((s32 **) (new_var + 0x10))) = get_resource_header_entry(temp_s0, 0x27E);
      FUN_001f5b70(temp_v0);
      FUN_002cea60();
      register_global_callback_record_for_context_index(2);

  }

  return;
}







