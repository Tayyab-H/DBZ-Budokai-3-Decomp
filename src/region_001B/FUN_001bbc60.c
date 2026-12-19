#include "m2c_prelude.h"

s32 is_phase_in_window_centered_at_180(s32 arg0, f32 arg1);
M2C_UNK reset_character_animation_action_state();
M2C_UNK reset_character_meta_control_state();
M2C_UNK set_character_render_scalar_disabled();

void FUN_001bbc60(u8 *arg0)
{
  f32 temp_f1;
  f32 temp_f1_2;
  s16 temp_v0;
  int new_var3;
  s16 temp_v0_2;
  s16 temp_v1_3;
  volatile char var_v0;
  u8 *temp_v1;
  u8 *temp_v1_2;
  s8 *new_var;
  s8 *new_var2;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  new_var2 = (s8 *) arg0;
  *((s16 *) (new_var2 + 0xCAC)) = 0xF;
  if ((*((s16 *) (new_var2 + 0xCAE))) == (*((s16 *) (new_var2 + 0xCAC))))
  {
    *((s16 *) (new_var2 + 0xCB0)) = (s16) ((*((s16 *) (new_var2 + 0xCB0))) + 1);
  }
  else
  {
    *((s16 *) (new_var2 + 0xCB0)) = 0;
  }
  if ((*((s16 *) (new_var2 + 0xCB4))) == 0)
  {
    temp_v1 = *((u8 **) (new_var2 + 0x17A0));
    if ((*((s16 *) (((s8 *) temp_v1) + 0x1A))) > 0)
    {
      *((s32 *) (new_var2 + 0xB70)) = (s32) ((s16 *)(temp_v1 + 0x18))[(*((s8 *) (new_var2 + 0x1FF9))) != 0];
    }
    else
    {
      ;
      *((s32 *) (new_var2 + 0xB70)) = (s32) (*((s16 *) (((s8 *) temp_v1) + 0x18)));
    }
    temp_v1_2 = *((u8 **) (new_var2 + 0x17A0));
    if ((*((s32 *) (((s8 *) temp_v1_2) + 8))) & 2)
    {
      *((s16 *) (new_var2 + 0x1A58)) = (s16) (*((s16 *) (((s8 *) temp_v1_2) + 0x10)));
      temp_v0 = *((s16 *) (((s8 *) (*((u8 **) (new_var2 + 0x17A0)))) + 0x16));
      if (temp_v0 != 0)
      {
        *((s16 *) (new_var2 + 0x1A58)) = temp_v0;
      }
    }
    else
    {
      *((s16 *) (new_var2 + 0x1A58)) = 0;
    }
  }
  else
  {
    temp_v0_2 = *((u16 *) (new_var2 + 0xCAC));
    switch (temp_v0_2)
    {
      case 0:
        *((u16 *) (new_var2 + 0xCB2)) = 1U;
        break;
        goto block_37;
        *((s8 *) (new_var + 0x2001)) = 0;

      case 1:
        *((u16 *) (new_var2 + 0xCB2)) = 2U;
        break;

      case 4:
        *((u16 *) (new_var2 + 0xCB2)) = 4U;
        break;
        *((s32 *) (new_var2 + 0x1A5A)) = 0;
        *((s16 *) (new_var2 + 0x1A5A)) = 0;
        *((s8 *) (new_var + 0x2002)) = 0;

      case 5:
        *((u16 *) (new_var2 + 0xCB2)) = 8U;
        break;

      *((s16 *) (new_var + 0xCB8)) = 0;
      case 6:
        *((u16 *) (new_var2 + 0xCB2)) = 0x10U;
        break;
        *((s8 *) (new_var2 + 0x1A58)) = temp_v0;
        *((u16 *) (new_var2 + 0xCB2)) = 0x40U;

      case 7:

      case 8:
        *((u16 *) (new_var2 + 0xCB2)) = 0x20U;
        break;
        *((s16 *) (new_var + 0xCB8)) = 0;
        *((s8 *) (new_var2 + 0xCB0)) = 0;

      case 9:
        *((u16 *) (new_var2 + 0xCB2)) = 0x40U;
        break;

      case 11:
        *((u16 *) (new_var2 + 0xCB2)) = 0x80U;
        break;
        *((s8 *) (new_var + 0x201A)) = 0;

      default:
        *((u16 *) (new_var2 + 0xCB2)) = 0U;
        break;

    }

    if ((*((s8 *) (new_var2 + 0x2010))) != 0)
    {
      *((u16 *) (new_var2 + 0xCB2)) = (u16) ((*((u16 *) (new_var2 + 0xCB2))) | 0x8000);
    }
    if ((*((s8 *) (new_var2 + 0x2011))) != 0)
    {
      *((u16 *) (new_var2 + 0xCB2)) = (u16) ((*((u16 *) (new_var2 + 0xCB2))) | 0x4000);
    }
    *((u8 **) (new_var2 + 0x17A0)) = (void *) 0;
    block_37:
    *((s16 *) (new_var2 + 0x1A58)) = 0;

  }
  *((s16 *) (new_var2 + 0x1A5A)) = 0;
  *((s16 *) (new_var2 + 0x1A5C)) = 0;
  reset_character_animation_action_state(arg0);
  new_var = new_var2;
  if ((*((s16 *) (new_var + 0xCB4))) == 0)
  {
    temp_f1 = *((f32 *) (((s8 *) (*((u8 **) (new_var + 0xB74)))) + 8));
    if ((*((f32 *) (new_var + 0xCA4))) < temp_f1)
    {
      *((f32 *) (new_var + 0xCA4)) = temp_f1;
    }
    temp_f1_2 = *((f32 *) (((s8 *) (*((u8 **) (new_var + 0xB74)))) + 0xC));
    if ((*((f32 *) (new_var + 0xCA8))) < temp_f1_2)
    {
      *((f32 *) (new_var + 0xCA8)) = temp_f1_2;
    }
  }
  temp_v1_3 = *((s16 *) (new_var + 0xCAE));
  if ((temp_v1_3 == 5) || (temp_v1_3 == 9))
  {
    *((s32 *) (new_var + 0x1770)) = 0;
  }
  *((s32 *) (new_var + 0xCB8)) = 0;
  *((s8 *) (new_var + 0x2003)) = (s8) (((*((s32 *) (((s8 *) (*((u8 **) (new_var + 0xB74)))) + 0x10))) & 0x10) != 0);
  *((s8 *) (new_var + 0x1FFD)) = 0;
  *((s16 *) (new_var + 0x181C)) = 0;
  *((s8 *) (new_var + 0x2001)) = 0;
  *((s8 *) (new_var + 0x2002)) = 0;
  *((s8 *) (new_var + 0x201B)) = 0;
  *((s8 *) (new_var + 0x2017)) = 0;
  *((s8 *) (new_var + 0x2019)) = (*((u8 *) (new_var + 0x2018)) = 0);
  if ((*((s16 *) (new_var + 0xCAE))) != 0xF)
  {
    *((s8 *) (new_var + 0x200C)) = 0;
  }
  if ((*((s16 *) (new_var + 0xCAE))) == 0x28)
  {
    *((s8 *) (new_var + 0x2019)) = 1;
    *((s8 *) (new_var + 0x201A)) = (s8) ((*((s8 *) (new_var + 0x201A))) + 1);
  }
  else
  {
    *((s8 *) (new_var + 0x2019)) = 0;
    *((s8 *) (new_var + 0x201A)) = 0;
  }
  if (is_phase_in_window_centered_at_180(*((s32 *) (new_var + 0x17AC)), 180.0f) != 0)
  {
    *((s8 *) (new_var + 0x2003)) = 1;
  }
  *((s8 *) (new_var + 0x2006)) = 1;
  set_character_render_scalar_disabled(arg0);
  reset_character_meta_control_state(arg0);
}














