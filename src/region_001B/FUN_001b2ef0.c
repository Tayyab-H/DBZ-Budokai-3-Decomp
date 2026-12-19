#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_001b2ef0 (._m2c_.L001B3094before). */

M2C_UNK reset_character_animation_action_state();

void FUN_001b2ef0(u8 *arg0)
{
  s16 temp_v0;
  volatile char var_v0;
  s32 var_v0_2;
  s8 *new_var;
  u8 *temp_v1;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  new_var = (s8 *) arg0;
  *((s16 *) (((s8 *) arg0) + 0xCAC)) = 0x2E;
  if ((*((s16 *) (((s8 *) arg0) + 0xCAE))) == (*((s16 *) (new_var + 0xCAC))))
  {
    *((s16 *) (((s8 *) arg0) + 0xCB0)) = (u16) ((*((s16 *) (((s8 *) arg0) + 0xCB0))) + 1);
  }
  else
  {
    *((s16 *) (((s8 *) arg0) + 0xCB0)) = 0;
  }
  temp_v0 = *((s16 *) (new_var + 0xCAC));
  switch (temp_v0)
  {
    case 0:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 1U;
      break;

    case 1:
      *((u16 *) (new_var + 0xCB2)) = 2U;
      break;

    case 4:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 4U;
      break;

    case 5:
      *((u16 *) (new_var + 0xCB2)) = 8U;
      break;

    case 6:
      *((u16 *) (new_var + 0xCB2)) = 0x10U;
      break;

    case 7:

    case 8:
      *((u16 *) (new_var + 0xCB2)) = 0x20U;
      break;

    case 9:
      *((u16 *) (new_var + 0xCB2)) = 0x40U;
      break;

    case 11:
      *((u16 *) (new_var + 0xCB2)) = 0x80U;
      break;

    default:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 0U;
      break;

  }

  if ((*((s8 *) (new_var + 0x2010))) != 0)
  {
    *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x8000);
  }
  if ((*((s8 *) (new_var + 0x2011))) != 0)
  {
    *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x4000);
  }
  temp_v1 = *((u8 **) (new_var + 0x17A0));
  if ((*((s16 *) (((s8 *) temp_v1) + 0x1A))) > 0)
  {
    *((s32 *) (new_var + 0xB78)) = ((s16 *) (temp_v1 + 0x18))[(*((s8 *) (new_var + 0x1FF9))) != 0];
  }
  else
  {
    *((s32 *) (new_var + 0xB78)) = (s32) (*((s16 *) (((s8 *) temp_v1) + 0x18)));
    if ((*((s8 *) (new_var + 0x1FF9))) != 0)
    {
      *((s32 *) (new_var + 0xB78)) = (*((s32 *) (((s8 *) arg0) + 0xB78))) + 0x100;
    }
  }
  *((s32 *) (new_var + 0xB70)) = *((s32 *) (new_var + 0xB78));
  var_v0_2 = (*((s16 *) (((s8 *) (*((u8 **) (new_var + 0x17A0)))) + 0x14))) - 1;
  if (var_v0_2 > 0)
  {
    var_v0_2 = (*((s16 *) (((s8 *) (*((u8 **) (new_var + 0x17A0)))) + 0x14))) - 1;
  }
  else
  {
    var_v0_2 = 0;
  }
  *((s16 *) (((s8 *) arg0) + 0xCB4)) = var_v0_2;
  reset_character_animation_action_state(arg0);
  *((s32 *) (((s8 *) arg0) + 0xCA4)) = 0;
  *((f32 *) (((s8 *) arg0) + 0xCA8)) = 0.1f;
  *((s32 *) (((s8 *) arg0) + 0xCB8)) = 0;
  *((s8 *) (((s8 *) arg0) + 0x2003)) = 1;
  *((s8 *) (((s8 *) arg0) + 0x1FFD)) = 1;
  *((s16 *) (((s8 *) arg0) + 0x181C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x1850)) = 0;
}







