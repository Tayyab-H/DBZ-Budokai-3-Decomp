#include "m2c_prelude.h"

M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
extern M2C_UNK (*D_00468460[])(void *);

void FUN_001b4c60(void *arg0)
{
  s8 *new_var;
  s32 var_v0;
  s8 *new_var4;
  s8 *new_var2;
  int new_var5;
  s8 *new_var3;
  new_var2 = (s8 *) arg0;
  new_var = (s8 *) arg0;
  advance_character_frame_state_with_unit_scale(arg0, 0);
  new_var3 = (s8 *) arg0;
  if (!((*((f32 *) (((s8 *) arg0) + 0xCB8))) <= 5.0f))
  {
    *((u16 *) (((s8 *) arg0) + 0xCB2)) = 1U;
    if ((*((s8 *) (new_var + 0x2010))) != 0)
    {
      *((u16 *) (new_var + 0xCB2)) = (u16) ((var_v0 = *((u16 *) (new_var + 0xCB2))) | 0x8000);
    }
    if ((*((s8 *) (new_var3 + 0x2011))) != 0)
    {
      var_v0 = *((u16 *) (new_var3 + 0xCB2));
      *((u16 *) (new_var2 + 0xCB2)) = (u16) (var_v0 | 0x4000);
    }
  }
  if ((*((s32 *) (new_var3 + 0xC64))) != 0)
  {
    *((s16 *) (new_var + 0xCB4)) = 1;
    *((s8 *) (new_var3 + 0x2004)) = 1;
    *((s8 *) (new_var + 0x1FFB)) = 1;
    *((s16 *) (new_var3 + 0xCB6)) = 0;
    *((s8 *) (new_var + 0x2006)) = 0;
    D_00468460[0](arg0);
    record_character_animation_status_event(1, arg0);
    return;
    *((s32 *) (new_var + 0xCB6)) = 0;
  }
  if ((*((s16 *) (new_var3 + 0x13A4))) > (0 - 1))
  {
    var_v0 = select_character_render_action_callback(arg0);
  }
  else
  {
    var_v0 = select_character_render_callback_from_animation_state(arg0);
  }
  if ((((u32) (var_v0 - 7)) > (2U - 1)) && (var_v0 != 5))
  {
    if (new_var5 = var_v0 == 6)
    {
      goto block_15;
    }
  }
  else
  {
    block_15:
    *((s16 *) (new_var + 0xCB4)) = 0;

    *((s8 *) (new_var + 0x2004)) = 1;
    new_var4 = new_var3 + 0x1FFB;
    *((s8 *) new_var4) = 1;
    if (var_v0 != 0xF)
    {
      *((s16 *) (new_var + 0xCB6)) = 0;
    }
    *((s8 *) (new_var + 0x2006)) = 0;
    D_00468460[var_v0](arg0);
    record_character_animation_status_event(1, arg0);
  }
}





