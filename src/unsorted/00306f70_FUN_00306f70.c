#include "m2c_prelude.h"

M2C_UNK FUN_00305e90();
M2C_UNK FUN_00306060();
M2C_UNK begin_fade_decrement();
s32 claim_tcb_callback_slot();
void configure_view_projection_state(void *arg0, float arg1, float arg2);
M2C_UNK fill_default_view_projection_parameters();
M2C_UNK initialize_mode_render_state();
M2C_UNK set_tcb_callback_slot_source();
M2C_UNK set_tcb_callback_slot_word_44();
M2C_UNK set_tcb_callback_slot_word_48();
M2C_UNK set_tcb_callback_slot_word_4c();
M2C_UNK set_tcb_callback_slot_word_50();
M2C_UNK set_tcb_callback_slot_word_54();
M2C_UNK transform_four_vectors_with_two_global_matrices();
extern M2C_UNK D_00454680[];
extern u8 *D_0047097C;
extern void FUN_00305b60();
extern void FUN_00305c20();
extern void FUN_00306d60();

void FUN_00306f70(u8 *arg0)
{
  int new_var2;
  u8 sp30[0x60];
  u8 *var_v1;
  s16 temp_a0;
  s8 *new_var;
  s32 temp_a0_2;
  u8 *temp_s1;
  temp_a0 = *((s16 *) (((s8 *) (*((u8 **) (((s8 *) D_0047097C) + 0xD0)))) + 4));
  if (temp_a0 == 3)
  {
    initialize_mode_render_state(temp_a0);
    FUN_00306060();
    temp_s1 = D_0047097C;
    *((s32 *) (((s8 *) temp_s1) + 4)) = claim_tcb_callback_slot(0x3000, 1, 1);
    fill_default_view_projection_parameters(&sp30);
    configure_view_projection_state(&sp30, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(0);
    new_var = (s8 *) temp_s1;
    temp_a0_2 = *((s32 *) (new_var + 4));
    if (temp_a0_2 != (-1))
    {
      set_tcb_callback_slot_source(temp_a0_2, *((s32 *) (new_var + 0xD4)));
      set_tcb_callback_slot_word_44(new_var2 = *((s32 *) (new_var + 4)), &(*D_00454680));
      set_tcb_callback_slot_word_48(*((s32 *) (new_var + 4)), &FUN_00305c20);
      set_tcb_callback_slot_word_4c(*((s32 *) (new_var + 4)), &FUN_00305b60);
      temp_s1 = &sp30;
      set_tcb_callback_slot_word_50(*((s32 *) (new_var + 4)), 0);
      set_tcb_callback_slot_word_54(*((s32 *) (new_var + 4)), 0);
    }
    FUN_00305e90();
    begin_fade_decrement(-1, 0);
    var_v1 = &FUN_00306d60;
    if ((&FUN_00306d60) == ((u8 *) 0))
    {
      var_v1 = (u8 *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}



