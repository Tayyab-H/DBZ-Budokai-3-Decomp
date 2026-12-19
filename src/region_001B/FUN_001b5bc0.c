#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_001b5bc0 (.L001B5D68). */

M2C_UNK reset_character_animation_action_state();
M2C_UNK set_character_animation_transform();

void FUN_001b5bc0(u8 *arg0)
{
  s8 *new_var;
  s16 temp_v0;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  *((s16 *) (((s8 *) arg0) + 0xCAC)) = 0x22;
  if ((*((s16 *) (((s8 *) arg0) + 0xCAE))) == (*((s16 *) (((s8 *) arg0) + 0xCAC))))
  {
    *((s16 *) (((s8 *) arg0) + 0xCB0)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0xCB0))) + 1);
  }
  else
  {
    *((s16 *) (((s8 *) arg0) + 0xCB0)) = 0;
  }
  new_var = (s8 *) arg0;
  temp_v0 = *((s16 *) (new_var + 0xCAC));
  switch (temp_v0)
  {
    case 0:
      *((u16 *) (new_var + 0xCB2)) = 1U;
      break;

    case 1:
      *((u16 *) (new_var + 0xCB2)) = 2U;
      break;

    case 4:
      *((u16 *) (new_var + 0xCB2)) = 4U;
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
      *((s32 *) (new_var + 0xCA8)) = 0;
      *((s32 *) (new_var + 0xCA8)) = 0;

    default:
      *((u16 *) (new_var + 0xCB2)) = 0U;
      break;
      *((s32 *) (new_var + 0xCA4)) = 0;

  }

  if ((*((s8 *) (new_var + 0x2010))) != 0)
  {
    *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x8000);
  }
  if ((*((s8 *) (new_var + 0x2011))) != 0)
  {
    *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x4000);
  }
  *((s32 *) (new_var + 0xB70)) = (s32) (((*((s16 *) (new_var + 0xCB4))) != 0) ? (0x27) : (0x2D));
  if ((*((s8 *) (new_var + 0x1FF9))) != 0)
  {
    *((s32 *) (new_var + 0xB70)) = (s32) ((*((s32 *) (new_var + 0xB70))) + 0x100);
  }
  reset_character_animation_action_state(arg0);
  if ((*((s8 *) (new_var + 0x1FF9))) == 0)
  {
    *((s32 *) (new_var + 0x1864)) = 8;
    set_character_animation_transform(arg0);
    *((s32 *) (new_var + 0xCA4)) = 0x3E99999A;
    *((s32 *) (new_var + 0xCA8)) = 0x3CA3D70A;
  }
  else
  {
    *((s32 *) (new_var + 0xCA4)) = 0x3F800000;
    *((s32 *) (new_var + 0xCA8)) = 0;
  }
  *((s32 *) (new_var + 0xCA4)) = 0;
  *((s32 *) (new_var + 0xCA8)) = 0x3DCCCCCD;
  *((s32 *) (new_var + 0xCB8)) = 0;
  *((s8 *) (new_var + 0x2003)) = 0;
  *((s8 *) (new_var + 0x1FFD)) = 0;
}




