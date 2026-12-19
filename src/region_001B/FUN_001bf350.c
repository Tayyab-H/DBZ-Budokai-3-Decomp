#include "m2c_prelude.h"

M2C_UNK FUN_001abd30();
M2C_UNK reset_character_animation_action_state();

void FUN_001bf350(u8 *arg0)
{
  s8 *new_var;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  *((s16 *) (((s8 *) arg0) + 0xCAC)) = 1;
  if ((*((s16 *) (((s8 *) arg0) + 0xCAE))) == (*((s16 *) (((s8 *) arg0) + 0xCAC))))
  {
    *((s16 *) (((s8 *) arg0) + 0xCB0)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0xCB0))) + 1);
  }
  else
  {
    *((s16 *) (((s8 *) arg0) + 0xCB0)) = 0;
  }
  *((s32 *) ((new_var = (s8 *) arg0) + 0xB70)) = 2;
  if ((*((s8 *) (((s8 *) arg0) + 0x1FF9))) != 0)
  {
    *((s32 *) (((s8 *) arg0) + 0xB70)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0xB70))) + 0x100);
  }
  reset_character_animation_action_state(arg0);
  FUN_001abd30(arg0 + 0x1360);
  *((s32 *) (((s8 *) arg0) + 0xCA4)) = 0x3E4CCCCD;
  *((s32 *) (((s8 *) arg0) + 0xCA8)) = 0x3E4CCCCD;
  *((s32 *) (((s8 *) arg0) + 0xCB8)) = 0;
  *((s8 *) (((s8 *) arg0) + 0x2003)) = 1;
  *((s8 *) (((s8 *) arg0) + 0x1FFD)) = 0;
  *((s16 *) (((s8 *) arg0) + 0x181C)) = 0;
  *((s16 *) (((s8 *) arg0) + 0xCB4)) = 0;
}

