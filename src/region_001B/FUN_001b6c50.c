#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_001b6c50 (.L001B6DE8). */

M2C_UNK FUN_001abd30();
M2C_UNK reset_character_animation_action_state();
M2C_UNK test_character_animation_event_condition();

void FUN_001b6c50(u8 *arg0)
{
  s8 *new_var;
  s16 temp_v0;
  volatile int new_var3;
  s32 var_v0;
  u8 *temp_v1;
  volatile int new_var2;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  *((s16 *) (((s8 *) arg0) + 0xCAC)) = 0x1D;
  new_var = (s8 *) arg0;
  if ((*((s16 *) (new_var + 0xCAE))) == (*((s16 *) (new_var + 0xCAC))))
  {
    *((s16 *) (new_var + 0xCB0)) = (s16) ((*((s16 *) (new_var + 0xCB0))) + 1);
  }
  else
  {
    *((s16 *) (new_var + 0xCB0)) = 0;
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
      *((s8 *) (new_var + 0x1FFD)) = 0;
      *((s8 *) (new_var + 0x2003)) = 0;

    default:
      *((u16 *) (new_var + 0xCB2)) = 0U;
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
  if ((*((s16 *) (new_var + 0xCB4))) != 0)
  {
    temp_v1 = *((u8 **) (new_var + 0x17A0));
    if ((((*((s16 *) (((s8 *) temp_v1) + 0x1A))) - 1) + 1) > 0)
    {
      *((s32 *)(new_var + 0xB70)) = ((s16 *)(temp_v1 + 0x18))[*((s8 *)(new_var + 0x1FF9)) != 0];
    }
    else
    {
      *((s32 *)(new_var + 0xB70)) = *((s16 *) (((s8 *) temp_v1) + 0x18));
    }
    *((s16 *) (new_var + 0x1A58)) = (s16) (*((s16 *) (((s8 *) (*((u8 **) (new_var + 0x17A0)))) + 0x10)));
    *((s16 *) (new_var + 0x1A5A)) = 0;
    reset_character_animation_action_state(arg0);
    test_character_animation_event_condition(arg0, *((s16 *) (((s8 *) (*((u8 **) (new_var + 0x17A0)))) + 0x10)), 0);
  }
  FUN_001abd30(arg0 + 0x1360);
  *((s16 *) (new_var + 0xAE4)) = 0;
  *((f32 *) (new_var + 0xADC)) = -1.0f;
  *((s32 *) (new_var + 0xAD4)) = 0x3F800000;
  *((s32 *) (new_var + 0xAD8)) = 0;
  *((s8 *) (new_var + 0xACE)) = 0;
  temp_v1 = arg0 + 0x980;
  *((s8 *) (new_var + 0xACF)) = 0;
  *((s8 *) (new_var + 0xAD0)) = 0;
  *((s8 *) (new_var + 0xAC8)) = 0;
  *((s32 *) (new_var + 0xAC0)) = 0;
  *((u8 **) (new_var + 0xAA0)) = (u8 *) (arg0 + 0x920);
  *((u8 **) (new_var + 0xAA4)) = (u8 *) (arg0 + 0x950);
  *((u8 **) (new_var + 0xAA8)) = temp_v1;
  *((u8 **) (new_var + 0xAAC)) = arg0 + 0x9B0;
  *((u8 **) (new_var + 0xAB0)) = (u8 *) (arg0 + 0x9E0);
  *((u8 **) (new_var + 0xAB4)) = (u8 *) (arg0 + 0xA10);
  *((u8 **) (new_var + 0xAB8)) = (u8 *) (arg0 + 0xA40);
  *((u8 **) (new_var + 0xABC)) = (u8 *) (arg0 + 0xA70);
  *((s8 *) (new_var + 0xAC9)) = 0;
  *((s8 *) (new_var + 0xACA)) = 0;
  *((s8 *) (new_var + 0xACB)) = 0;
  *((s8 *) (new_var + 0xACC)) = 0;
  *((s8 *) (new_var + 0xACD)) = 0;
  *((s32 *) (new_var + 0xB64)) = 0;
  *((f32 *) (new_var + 0xADC)) = 10000.0f;
  *((s32 *) (new_var + 0xCB8)) = 0;
  *((s8 *) (new_var + 0x2003)) = 0;
  *((s8 *) (new_var + 0x1FFD)) = 0;
  *((s16 *) (new_var + 0x181C)) = 0;
  *((s16 *) (new_var + 0xCB4)) = 0;
  *((s8 *) (new_var + 0x2017)) = 0;
  *((s8 *) (new_var + 0x2018)) = 0;
  cancel_character_animation_transition(arg0);
}









