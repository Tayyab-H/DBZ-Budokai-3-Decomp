#include "m2c_prelude.h"

M2C_UNK set_character_animation_transform();
extern s32 D_00470570;

s32 set_character_animation_mode_script_action(void *arg0, void *arg1)
{
  int new_var3;
  void *new_var;
  s32 temp_a1;
  void *temp_a0;
  void *temp_v1;
  s8 *new_var2;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_a1 = *((s32 *) (((s8 *) temp_v1) + 0));
  new_var3 = (*((s32 *) (((s8 *) temp_v1) + 4))) * 4;
  temp_a0 = *((void **) (((s8 *) (new_var3 + D_00470570)) + 0x8934));
  new_var2 = (s8 *) (new_var = temp_a0);
  if ((*((s8 *) (((s8 *) temp_a0) + 0x1FF9))) == temp_a1)
  {
    return 1;
  }
  *((s8 *) (new_var2 + 0x1FF9)) = (s8) temp_a1;
  if (temp_a1 == 0)
  {
    *((s32 *) (((s8 *) new_var) + 0x1864)) = 9;
  }
  else
  {
    ;
    *((s32 *) (((s8 *) new_var) + 0x1864)) = 3;
  }
  set_character_animation_transform(new_var, temp_a1);
  return 1;
}


