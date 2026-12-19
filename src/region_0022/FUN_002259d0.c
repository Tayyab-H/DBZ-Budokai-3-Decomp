#include "m2c_prelude.h"

s32 find_character_animation_scale_key_index();
extern void *D_0046FDFC;

void FUN_002259d0(void *arg0)
{
  s32 new_var[2];
  void *temp_s1;
  temp_s1 = D_0046FDFC;
  new_var[0] = find_character_animation_scale_key_index(*((s32 *) (((s8 *) arg0) + 0)));
  new_var[1] = find_character_animation_scale_key_index(*((s32 *) (((s8 *) arg0) + 4)));
  *((s32 *) (((s8 *) temp_s1) + 0xE30)) = (s32) ((*((s32 *) (((s8 *) temp_s1) + 0xE30))) | 4);
  *((s32 *) (((s8 *) temp_s1) + 0xE34)) = new_var[0];
  *((s32 *) (((s8 *) temp_s1) + 0xE38)) = new_var[1];
}

