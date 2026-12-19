#include "m2c_prelude.h"

M2C_UNK FUN_00305cb0();
M2C_UNK begin_fade_decrement();
s32 claim_tcb_callback_slot();
M2C_UNK set_tcb_callback_slot_source();
M2C_UNK set_tcb_callback_slot_word_44();
M2C_UNK set_tcb_callback_slot_word_48();
M2C_UNK set_tcb_callback_slot_word_4c();
M2C_UNK set_tcb_callback_slot_word_50();
M2C_UNK set_tcb_callback_slot_word_54();
extern M2C_UNK D_00454680[];
extern u8 *D_0047097C;
extern void FUN_00305a30();
extern void FUN_00305ad0();
extern void FUN_00306500();

void FUN_00306620(u8 *arg0)
{
  u8 *var_v0;
  s32 temp_a0;
  s8 *new_var;
  u8 *temp_s0;
  temp_s0 = D_0047097C;
  *((s32 *) (temp_s0 + 4)) = claim_tcb_callback_slot(0x3000, 1, 1);
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 4));
  if (temp_a0 != (-1))
  {
    new_var = (s8 *) temp_s0;
    set_tcb_callback_slot_source(temp_a0, *((s32 *) (new_var + 0xD8)));
    set_tcb_callback_slot_word_44(*((s32 *) (new_var + 4)), &(*D_00454680));
    set_tcb_callback_slot_word_48(*((s32 *) (new_var + 4)), &FUN_00305ad0);
    set_tcb_callback_slot_word_4c(*((s32 *) (new_var + 4)), &FUN_00305a30);
    set_tcb_callback_slot_word_50(*((s32 *) (new_var + 4)), 0);
    set_tcb_callback_slot_word_54(*((s32 *) (new_var + 4)), 0);
  }
  FUN_00305cb0();
  var_v0 = &FUN_00306500;
  *((M2C_UNK **)((s8 *)arg0 + 0x1C)) = var_v0 == 0 ? 0 : var_v0;
  begin_fade_decrement(-1, 0);
}



