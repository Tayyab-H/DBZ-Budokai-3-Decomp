#include "m2c_prelude.h"
#include "character_animation_action_abi.h"

M2C_UNK FUN_001abd30();
M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern M2C_UNK D_00468460[];

void FUN_001b3190(u8 *arg0)
{
  s8 *new_var3;
  s8 *new_var2;
  s32 var_v0;
  int new_var4;
  s8 *new_var;
  new_var2 = (s8 *) arg0;
  new_var = (s8 *) arg0;
  if ((*((f32 *) (new_var + 0xC60))) <= 10.0f)
  {
    new_var3 = (s8 *) arg0;
    *((u16 *) (arg0 + 0xCB2)) = 1U;
    if ((*((s8 *) (new_var + 0x2010))) != 0)
    {
      *((u16 *) (new_var3 + 0xCB2)) = (u16) ((*((u16 *) (new_var2 + 0xCB2))) | 0x8000);
    }
    new_var3 = arg0;
    if ((*((s8 *) (((s8 *) arg0) + 0x2011))) != 0)
    {
      *((u16 *) (((s8 *) new_var3) + 0xCB2)) = (u16) (new_var4 = (*((u16 *) (new_var + 0xCB2))) | 0x4000);
    }
  }
  else
  {
    FUN_001abd30(arg0 + 0x1360);
  }
  advance_character_frame_state_with_unit_scale(arg0, 0);
  new_var2 = (s16 *) arg0;
  if ((*((s32 *) (new_var + 0xC64))) != 0)
  {
    *((s32 *) (new_var2 + 0x1864)) = 1;
    if (((*((s8 *) (((s8 *) arg0) + 0x1FF9))) != 0) && ((((*((f32 *) (new_var + 0x44))) - (*((f32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0xBB4)))) + 0xC)))) - (*((f32 *) (new_var + 0x1844)))) <= 0.0f))
    {
      *((s8 *) (new_var + 0x1FF9)) = 0;
      *((s32 *) (arg0 + 0x1864)) = (*((s32 *) (((s8 *) arg0) + 0x1864))) | 8;
      *((s32 *) (new_var + 0xCA4)) = 0x3F000000;
      *((s32 *) (new_var + 0xCA8)) = 0x3E4CCCCD;
    }
    set_character_animation_transform(arg0);
    if ((*((s16 *) (new_var + 0x13A4))) > (0 - 1))
    {
      var_v0 = select_character_render_action_callback(arg0);
    }
    else
    {
      var_v0 = select_character_render_callback_from_animation_state(arg0);
    }
    if (var_v0 == 0)
    {
      *((s16 *) (new_var + 0xCB4)) = 1;
    }
    else
    {
      *((s16 *) (new_var + 0xCB4)) = 0;
    }
    *((s8 *) (((s8 *) arg0) + 0x2004)) = 1;
    *((s8 *) (((s8 *) arg0) + 0x1FFB)) = 1;
    if (var_v0 != 0xF)
    {
      *((s16 *) (new_var + 0xCB6)) = 0;
    }
    *((s8 *) (new_var + 0x2006)) = 0;
    ((M2C_UNK (*)()) (*((s32 *) ((new_var = &(*D_00468460)) + (var_v0 * 4)))))(arg0);
    record_character_animation_status_event(1, arg0);
    FUN_001dd680(arg0, 0);
  }
}
