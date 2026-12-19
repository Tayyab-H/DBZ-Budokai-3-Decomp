#include "m2c_prelude.h"

M2C_UNK reset_character_animation_track_selection();
extern s32 D_00470570;

s32 reset_character_animation_track_action(u8 *arg0, u8 *arg1)
{
  u8 *temp_a0;
  u8 *temp_a1;
  s32 new_var;
  temp_a0 = *((u8 **) (((s8 *) arg1) + 0x2C));
  temp_a1 = (unsigned char *) (((*((s32 *) (((s8 *) temp_a0) + 4))) * 4) + (new_var = D_00470570));
  reset_character_animation_track_selection(((*((s32 *) (((s8 *) temp_a1) + 0x8934))) + ((*((s32 *) (((s8 *) temp_a0) + 0))) * 0x680)) + 0x650, temp_a1);
  return 1;
}

