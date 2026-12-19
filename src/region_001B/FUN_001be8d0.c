#include "m2c_prelude.h"

M2C_UNK register_character_se_play_task();
M2C_UNK reset_character_animation_action_state();

void FUN_001be8d0(void *arg0)
{
  s8 *new_var;
  s16 temp_v0;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  new_var = (s8 *) arg0;
  *((s16 *) (new_var + 0xCAC)) = 4;
  if ((*((s16 *) (((s8 *) arg0) + 0xCAE))) == (*((s16 *) (((s8 *) arg0) + 0xCAC))))
  {
    *((s16 *) (((s8 *) arg0) + 0xCB0)) = (u16) ((*((s16 *) (new_var + 0xCB0))) + 1);
  }
  else
  {
    *((s16 *) (new_var + 0xCB0)) = 0;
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
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 8U;
      break;

    case 6:
      *((u16 *) (new_var + 0xCB2)) = 0x10U;
      break;

    case 7:

    case 8:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 0x20U;
      break;

    case 9:
      *((u16 *) (new_var + 0xCB2)) = 0x40U;
      break;

    case 11:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 0x80U;
      break;

    default:
      *((u16 *) (new_var + 0xCB2)) = 0U;
      break;

  }

  if ((*((s8 *) (new_var + 0x2010))) != 0)
  {
    *((u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x8000);
  }
  if ((*((s8 *) (((s8 *) arg0) + 0x2011))) != 0)
  {
    *((u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0xCB2))) | 0x4000);
  }
  *((s16 *) (((s8 *) arg0) + 0xCB4)) = 0;
  *((s32 *) (new_var + 0xB70)) = 0xF;
  if ((*((s8 *) (new_var + 0x1FF9))) != 0)
  {
    *((s32 *) (((s8 *) arg0) + 0xB70)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0xB70))) + 0x100);
  }
  reset_character_animation_action_state(arg0);
  *((s32 *) (new_var + 0xCA4)) = 0x3F800000;
  *((s32 *) (((s8 *) arg0) + 0xCA8)) = 0;
  *((s32 *) (((s8 *) arg0) + 0xCB8)) = 0;
  *((s8 *) (((s8 *) arg0) + 0x2003)) = 1;
  *((s8 *) (new_var + 0x1FFD)) = 0;
  *((s16 *) (((s8 *) arg0) + 0x181C)) = 0;
  register_character_se_play_task(arg0);
}

