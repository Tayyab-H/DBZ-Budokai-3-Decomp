#include "m2c_prelude.h"

M2C_UNK refresh_character_animation_binding_if_ready();
M2C_UNK refresh_character_animation_resource_binding();
M2C_UNK select_character_animation_variant();
M2C_UNK select_character_animation_variant_for_meta_index();
extern s32 D_00470570;

s32 select_character_animation_script_action(void *arg0, void *arg1)
{
  s32 temp_a1;
  s32 new_var2[2];
  s32 temp_a2;
  s32 temp_s1;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_a1 = *((s32 *) (((s8 *) temp_v0) + 0));
  new_var2[0] = (*((s32 *) (((s8 *) temp_v0) + 8))) * 4;
  temp_a2 = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_s1 = *((s32 *) (((s8 *) (new_var2[0] + D_00470570)) + 0x8934));
  new_var2[1] = (temp_s1 + (temp_a2 * 0x680)) + 0x650;
  if (temp_a2 == 0)
  {
    select_character_animation_variant_for_meta_index(temp_s1, temp_a1, temp_a2);
    refresh_character_animation_binding_if_ready(temp_s1);
  }
  else
  {
    select_character_animation_variant(new_var2[1], temp_a1, temp_a2);
    refresh_character_animation_resource_binding(new_var2[1]);
  }
  return 1;
}



