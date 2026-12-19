#include "m2c_prelude.h"

M2C_UNK reset_character_animation_action_state();
M2C_UNK set_character_status_property_value_if_valid();

void FUN_001bde30(void *arg0)
{
  unsigned int new_var3;
  s32 *new_var5;
  s8 *new_var;
  s8 *new_var2;
  s8 *new_var4;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  *((s16 *) (((s8 *) arg0) + 0xCAC)) = 6;
  new_var2 = (s8 *) arg0;
  if ((*((s16 *) (new_var2 + 0xCAE))) == (*((s16 *) (new_var2 + 0xCAC))))
  {
    *((s16 *) (new_var2 + 0xCB0)) = (s16) ((*((s16 *) (new_var2 + 0xCB0))) + 1);
  }
  else
  {
    *((s16 *) (new_var2 + 0xCB0)) = 0;
  }
  *((u16 *) (new_var2 + 0xCB2)) = 0x80U;
  if ((*((s8 *) (new_var2 + 0x2010))) != 0)
  {
    *((u16 *) (new_var2 + 0xCB2)) = (u16) (new_var3 = (*((u16 *) (new_var2 + 0xCB2))) | 0x8000);
  }
  new_var5++;
  new_var5--;
  new_var = new_var2;
  new_var4 = new_var;
  new_var4 = new_var4 + 0xCB2;
  if ((*((s8 *) (new_var + 0x2011))) != 0)
  {
    *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) new_var4)) | 0x4000);
  }
  *((s32 *) (new_var + 0xB70)) = 6;
  if ((*((s8 *) (new_var + 0x1FF9))) != 0)
  {
    *((s32 *) (new_var + 0xB70)) = (s32) ((*((s32 *) (new_var + 0xB70))) + 0x100);
  }
  reset_character_animation_action_state(arg0);
  *((s32 *) (new_var + 0xCA4)) = 0x3DCCCCCD;
  *((s32 *) (new_var + 0xCA8)) = 0x3DCCCCCD;
  *((s32 *) (new_var + 0xCB8)) = 0;
  *((s8 *) (new_var + 0x2003)) = 1;
  *((s8 *) (new_var + 0x1FFD)) = 0;
  *((s16 *) (new_var + 0x181C)) = 0;
  set_character_status_property_value_if_valid(arg0, 0x20, 0);
}



