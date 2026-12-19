#include "m2c_prelude.h"

M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
M2C_UNK reset_character_animation_action_state();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern M2C_UNK D_00468460[];

void FUN_001bf450(u8 *arg0)
{
  s8 *new_var;
  s32 var_v0;
  *((s8 *) (((s8 *) arg0) + 0x2003)) = 1;
  advance_character_frame_state_with_unit_scale(arg0, 0);
  new_var = (s8 *) arg0;
  if (((*((s8 *) (((s8 *) arg0) + 0x1FF9))) != 0) && ((((*((f32 *) (((s8 *) arg0) + 0x44))) - (*((f32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0xBB4)))) + 0xC)))) - (*((f32 *) (new_var + 0x1844)))) <= 0.0f))
  {
    *((s8 *) (new_var + 0x1FF9)) = 0;
    *((s32 *) (((s8 *) arg0) + 0xB70)) = 0;
    reset_character_animation_action_state(arg0);
    *((s32 *) (((s8 *) arg0) + 0x1864)) = 8;
    set_character_animation_transform(arg0);
    *((s32 *) (new_var + 0xCA4)) = 0;
    *((s32 *) (((s8 *) arg0) + 0xCA8)) = 0x3CA3D70A;
  }
  if ((*((s16 *) (((s8 *) arg0) + 0x13A4))) > (0 - 1))
  {
    var_v0 = select_character_render_action_callback(arg0);
  }
  else
  {
    var_v0 = select_character_render_callback_from_animation_state(arg0);
  }
  if ((var_v0 >= 0) && (var_v0 != (*((s16 *) (((s8 *) arg0) + 0xCAC)))))
  {
    *((s16 *) (new_var + 0xCB4)) = 0;
    *((s8 *) (((s8 *) arg0) + 0x2004)) = 1;
    *((s8 *) (new_var + 0x1FFB)) = 1;
    if (var_v0 != 0xF)
    {
      *((s16 *) (new_var + 0xCB6)) = 0;
    }
    *((s8 *) (new_var + 0x2006)) = 0;
    ((M2C_UNK (*)()) (*((s32 *) ((new_var = &(*D_00468460)) + (var_v0 * 4)))))(arg0);
    record_character_animation_status_event(1, arg0);
  }
}


