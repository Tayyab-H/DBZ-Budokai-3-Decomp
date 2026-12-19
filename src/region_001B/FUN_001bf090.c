#include "m2c_prelude.h"

M2C_UNK reset_character_animation_action_state();

void FUN_001bf090(void *arg0)
{
  s8 *new_var4;
  s8 *new_var;
  unsigned int new_var3;
  int new_var5;
  s8 *new_var2;
  new_var4 = (s8 *) arg0;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  *((s16 *) (((s8 *) arg0) + 0xCAC)) = 2;
  new_var2 = new_var4;
  if ((*((s16 *) (new_var2 + 0xCAE))) == (*((s16 *) (new_var2 + 0xCAC))))
  {
    new_var5 = 0xCB0;
    *((s16 *) (new_var2 + 0xCB0)) = (s16) ((*((s16 *) (new_var2 + new_var5))) + 1);
  }
  else
  {
    *((s16 *) (new_var2 + 0xCB0)) = 0;
  }
  *((u16 *) (new_var2 + 0xCB2)) = 1U;
  if ((*((s8 *) (new_var2 + 0x2010))) != 0)
  {
    new_var3 = (*((u16 *) (new_var2 + 0xCB2))) | 0x8000;
    *((u16 *) (new_var2 + 0xCB2)) = (u16) new_var3;
  }
  if ((*((s8 *) (new_var2 + 0x2011))) != 0)
  {
    new_var3 = *((u16 *) (new_var4 + 0xCB2));
    *((u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) (new_var3 | 0x4000);
  }
  *((s32 *) (((s8 *) arg0) + 0xB70)) = 3;
  new_var = new_var4;
  if ((*((s8 *) (new_var + 0x1FF9))) != 0)
  {
    *((s32 *) (new_var + 0xB70)) = (s32) ((*((s32 *) (new_var + 0xB70))) + 0x100);
  }
  reset_character_animation_action_state(arg0);
  *((s32 *) (new_var + 0xCA4)) = 0x3DCCCCCD;
  *((s32 *) (new_var + 0xCA8)) = 0x3DCCCCCD;
  *((s32 *) (new_var + 0xCB8)) = 0;
  *((s8 *) (((s8 *) arg0) + 0x2003)) = 1;
  *((s8 *) (((s8 *) arg0) + 0x1FFD)) = 0;
  *((s16 *) (((s8 *) arg0) + 0x181C)) = 0;
}



