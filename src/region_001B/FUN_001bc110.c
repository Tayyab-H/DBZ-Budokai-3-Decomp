#include "m2c_prelude.h"

M2C_UNK reset_character_animation_action_state();

void FUN_001bc110(u8 *arg0)
{
  s32 var_v0;
  s8 *new_var;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  *((s16 *) (((s8 *) arg0) + 0xCAC)) = 0xD;
  new_var = (s8 *) arg0;
  if ((*((s16 *) (new_var + 0xCAE))) == (*((s16 *) (((s8 *) arg0) + 0xCAC))))
  {
    *((s16 *) (new_var + 0xCB0)) = (s16) ((*((s16 *) (new_var + 0xCB0))) + 1);
  }
  else
  {
    *((s16 *) (new_var + 0xCB0)) = 0;
  }
  *((u16 *) (new_var + 0xCB2)) = 1U;
  if ((*((s8 *) (((s8 *) arg0) + 0x2010))) != 0)
  {
    *((u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x8000);
  }
  if ((*((s8 *) (new_var + 0x2011))) != 0)
  {
    *((u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0xCB2))) | 0x4000);
  }
  if ((f32) (*((s32 *) (new_var + 0x17AC))) > 3.1415927f) { var_v0 = 0x13; } else { var_v0 = 0x12; }
  *((s32 *) (new_var + 0xB70)) = var_v0;
  if ((*((s8 *) (new_var + 0x1FF9))) != 0)
  {
    *((s32 *) (((s8 *) arg0) + 0xB70)) = (s32) ((*((s32 *) (new_var + 0xB70))) + 0x100);
  }
  reset_character_animation_action_state(arg0);
  *((s32 *) (new_var + 0xCA4)) = 0x3DCCCCCD;
  *((s32 *) (((s8 *) arg0) + 0xCA8)) = 0x3CA3D70A;
  *((s32 *) (new_var + 0xCB8)) = 0;
  *((s8 *) (new_var + 0x2003)) = 1;
  *((s8 *) (((s8 *) arg0) + 0x1FFD)) = 0;
  *((s16 *) (((s8 *) arg0) + 0x181C)) = 0;
}

