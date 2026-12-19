#include "m2c_prelude.h"

void FUN_00131d00(void *arg0, s32 arg1, float arg2, float arg3);
s32 FUN_00283bf0();
M2C_UNK FUN_00283c20();
M2C_UNK begin_fade_increment();
void configure_view_projection_state(void *arg0, float arg1, float arg2);
M2C_UNK retire_tcb_records_for_callback_slot();
M2C_UNK transform_four_vectors_with_two_global_matrices();
extern void *D_0047097C;
extern void FUN_00306620();

void FUN_003066f0(void *arg0)
{
  s32 sp30[24];
  void *var_v1;
  void *temp_s0;
  temp_s0 = D_0047097C;
  FUN_00131d00(sp30, 0, 0.0f, 0.0f);
  configure_view_projection_state(sp30, 0.0f, 0.0f);
  transform_four_vectors_with_two_global_matrices(0);
  if (FUN_00283bf0() >= 8)
  {
    FUN_00283c20();
    begin_fade_increment(9, 0);
    retire_tcb_records_for_callback_slot(*((s32 *) (((s8 *) temp_s0) + 4)));
    var_v1 = &FUN_00306620;
    *((s32 *) (((s8 *) temp_s0) + 8)) = 0;
    if ((&FUN_00306620) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}




