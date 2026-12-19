#include "m2c_prelude.h"

M2C_UNK FUN_00209450();
M2C_UNK cleanup_callback_record_registry();
M2C_UNK dispatch_scene_effect_callback_for_current_row();
M2C_UNK initialize_scene_effect_callback_records_for_current_row();
M2C_UNK prepare_dual_context_records();
extern u8 *D_0051CD00[];
extern s32 D_0051CD20[];

s32 FUN_002532b0(void)
{
  if ((*((s32 *) (D_0051CD00[0] + 4))) > (2 - 1))
  {
    dispatch_scene_effect_callback_for_current_row();
    cleanup_callback_record_registry();
    FUN_00209450(0x02000000, 1);
    *D_0051CD20 ^= 1;
    prepare_dual_context_records(1);
    initialize_scene_effect_callback_records_for_current_row();
  }
  return 1;
}


