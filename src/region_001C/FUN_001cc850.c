#include "m2c_prelude.h"

M2C_UNK reset_character_animation_record_resources();
extern s32 D_00470570;

s32 FUN_001cc850(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  reset_character_animation_record_resources(*((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934)), 0);
  return 1;
}

