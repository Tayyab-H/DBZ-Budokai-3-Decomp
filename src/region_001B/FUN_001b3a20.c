#include "m2c_prelude.h"

M2C_UNK FUN_001d7cc0();
M2C_UNK reset_character_animation_action_state();
M2C_UNK reset_character_animation_event_state();
M2C_UNK update_character_meta_control_target();

void FUN_001b3a20(u8 *arg0)
{
  s16 temp_v0;
  s16 temp_cb4;
  s8 *new_var;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  new_var = (s8 *) arg0;
  *((s16 *) (new_var + 0xCAC)) = 0x2A;
  if ((*((s16 *) (new_var + 0xCAE))) == (*((s16 *) (new_var + 0xCAC))))
  {
    *((s16 *) (new_var + 0xCB0)) = (*((s16 *) (((s8 *) arg0) + 0xCB0))) + 1;
  }
  else
  {
    *((s16 *) (((s8 *) arg0) + 0xCB0)) = 0;
  }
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
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 0x10U;
      break;

    case 7:

    case 8:
      *((u16 *) (new_var + 0xCB2)) = 0x20U;
      break;

    case 9:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 0x40U;
      break;

    case 11:
      *((u16 *) (new_var + 0xCB2)) = 0x80U;
      break;

    default:
      *((u16 *) (new_var + 0xCB2)) = 0U;
      break;

  }

  if ((*((s8 *) (((s8 *) arg0) + 0x2010))) != 0)
  {
    *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0xCB2))) | 0x8000);
  }
  if ((*((s8 *) (((s8 *) arg0) + 0x2011))) != 0)
  {
    *((u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0xCB2))) | 0x4000);
  }
  temp_cb4 = *((s16 *) (new_var + 0xCB4));
  *((s32 *) (((s8 *) arg0) + 0xB70)) = (s32) ((temp_cb4 != 0) ? (0x38) : (0x39));
  if ((*((s8 *) (new_var + 0x1FF9))) != 0)
  {
    *((s32 *) (new_var + 0xB70)) = (s32) ((*((s32 *) (new_var + 0xB70))) + 0x100);
  }
  reset_character_animation_action_state(arg0);
  *((s32 *) (new_var + 0xCA4)) = 0;
  *((s32 *) (new_var + 0xCA8)) = 0x3DCCCCCD;
  *((s32 *) (((s8 *) arg0) + 0xCB8)) = 0;
  *((s8 *) (new_var + 0x2003)) = 0;
  *((s8 *) (new_var + 0x1FFD)) = 0;
  *((s16 *) (((s8 *) arg0) + 0x181C)) = 0;
  reset_character_animation_event_state(arg0, 0);
  if ((*((s8 *) (((s8 *) arg0) + 0x200F))) > 0)
  {
    *((s8 *) (new_var + 0x200F)) = 2;
  }
  update_character_meta_control_target(arg0);
  FUN_001d7cc0(arg0, 2);
}

