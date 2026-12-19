#include "m2c_prelude.h"
#include "character_animation_action_abi.h"

M2C_UNK evaluate_character_animation_condition();
M2C_UNK set_character_status_property_value_if_valid();
extern void *D_00470570;

s32 FUN_001cb7e0(void *arg0, void *arg1)
{
  s32 new_var3;
  s8 *new_var;
  void *temp_s0;
  void *new_var2;
  temp_s0 = *((void **) (((s8 *) (((s8 *) (((*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4))) + (s32) D_00470570)) + 0x8934));
  new_var2 = D_00470570;
  *((s8 *) (((s8 *) new_var2) + 0x8AB1)) = (s8) ((new_var3 = *((s32 *) (((s8 *) (*((void **) (((s8 *) temp_s0) + 0x1354)))) + 0x1350))) + 1);
  new_var = (s8 *) temp_s0;
  *((s8 *) (new_var + 0x1FF8)) = -1;
  *((s32 *) (((s8 *) (*((void **) (new_var + 0x1354)))) + 0x1AC4)) = 0;
  FUN_001dd680(temp_s0, 0);
  evaluate_character_animation_condition(*((void **) (new_var + 0x1354)), 9);
  set_character_status_property_value_if_valid(*((void **) (new_var + 0x1354)), 0x1C, 1);
  return 1;
}
