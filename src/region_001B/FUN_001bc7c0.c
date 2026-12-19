#include "m2c_prelude.h"

M2C_UNK advance_character_frame_state_with_unit_scale();
s32 is_phase_in_window_centered_at_180(s32, f32);
f32 measure_maximum_context_planar_distance();
M2C_UNK record_character_animation_status_event();
M2C_UNK reset_character_animation_action_state();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern M2C_UNK D_00468460[];
extern M2C_UNK (*D_00468490[])(u8 *, s32);

void FUN_001bc7c0(u8 *arg0)
{
  s8 *new_var4;
  s8 *new_var3;
  s32 var_a1;
  s16 *new_var5;
  s32 var_v0;
  s8 *new_var2;
  s32 var_v0_2;
  volatile int new_var;
  advance_character_frame_state_with_unit_scale(arg0, 0);
  new_var2 = (s8 *) arg0;
  if (((*((s16 *) (new_var2 + 0xCB4))) == 0) && ((*((s32 *) (new_var2 + 0xC64))) != 0))
  {
    new_var4 = new_var2;
    new_var4 = new_var4 + 0xB70;
    *((s32 *) new_var4) = 0xD;
    if ((*((s8 *) (new_var2 + 0x1FF9))) != 0)
    {
      *((s32 *) new_var4) = ((*((s32 *) (((s8 *) arg0) + 0xB70))) + 0x100);
    }
    reset_character_animation_action_state(arg0);
    *((s32 *) (((s8 *) arg0) + 0xCA4)) = 0x3DCCCCCD;
    *((s32 *) (new_var2 + 0xCA8)) = 0x3E99999A;
    *((s16 *) (((s8 *) arg0) + 0xCB4)) = 1;
  }
  if ((*((s8 *) (new_var2 + 0x1FF9))) != 0)
  {
    if ((((*((f32 *) (((s8 *) arg0) + 0x44))) - (*((f32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0xBB4)))) + 0xC)))) - (*((f32 *) (((s8 *) arg0) + 0x1844)))) <= 0.0f)
    {
      *((s8 *) (((s8 *) arg0) + 0x1FF9)) = 0;
      *((s32 *) (new_var2 + 0xB70)) = 0xD;
      reset_character_animation_action_state(arg0);
      *((s32 *) (new_var2 + 0x1864)) = 8;
      set_character_animation_transform(arg0);
      *((s32 *) (((s8 *) arg0) + 0xCA4)) = 0;
      *((s32 *) (new_var2 + 0xCA8)) = 0x3CA3D70A;
    }
  }
  else
  {
    if (((((*((s16 *) (((s8 *) arg0) + 0x13A4))) > (0 - 1)) && (!(measure_maximum_context_planar_distance(0) < 15.0f))) && (((s16 *)(arg0 + 0x14C4))[(*((s32 *)(new_var2 + 0x13C0))) * 2] == (-1))) && (is_phase_in_window_centered_at_180(*((s32 *) (((s8 *) arg0) + 0x17AC)), 180.0f) == 0))
    {
      *((s8 *) (new_var2 + 0x1FF9)) = 1;
      *((s32 *) (arg0 + 0xB70)) = 0xD;
      if ((*((s8 *) (((s8 *) arg0) + 0x1FF9))) != 0)
      {
        *((s32 *) (((s8 *) arg0) + 0xB70)) = (s32) ((*((s32 *) (arg0 + 0xB70))) + 0x100);
      }
      reset_character_animation_action_state(arg0);
      *((s32 *) (new_var2 + 0x1864)) = 4;
      set_character_animation_transform(arg0);
      *((s32 *) (((s8 *) arg0) + 0xCA4)) = 0;
      *((s32 *) (new_var2 + 0xCA8)) = 0x3C23D70A;

    }
  }
  if ((((*((s16 *) (((s8 *) arg0) + 0x13A4))) + 1) - 1) > (0 - 1))
  {
    var_v0_2 = select_character_render_action_callback(arg0);
  }
  else
  {
    var_v0_2 = select_character_render_callback_from_animation_state(arg0);
  }
  var_a1 = var_v0_2;
  if ((((*((s16 *) (new_var2 + 0xCB4))) == 1) && (!((*((f32 *) (((s8 *) arg0) + 0xCB8))) < 60.0f))) && (var_a1 == 0xB))
  {
    var_a1 = 0xC;
  }
  if ((var_a1 >= 0) && (var_a1 != (*((s16 *) (((s8 *) arg0) + 0xCAC)))))
  {
    new_var3 = (s8 *) arg0;
    new_var3 = new_var3 + 0xCB6;
    *((s32 *) (new_var2 + 0x1770)) = 0;
    *((s16 *) (new_var2 + 0xCB4)) = 0;
    if ((var_a1 == 7) || (var_a1 == 8))
    {
      *((s8 *) (((s8 *) arg0) + 0x2004)) = 1;
      ;
      *((s8 *) (new_var2 + 0x1FFB)) = 1;
      if (var_a1 != 0xF)
      {
        *((s16 *) (new_var2 + 0xCB6)) = 0;
      }
      *((s8 *) (((s8 *) arg0) + 0x2006)) = 0;
      ((M2C_UNK (*)()) (*((s32 *) ((&(*(new_var4 = D_00468460))) + (var_a1 * 4)))))(arg0, var_a1);
      record_character_animation_status_event(1, arg0);
      var_a1 = 0xC;
      return;
      *((s32 *) (((s8 *) arg0) + 0xCA4)) = 0;
      *((s32 *) (new_var2 + 0x1FFB)) = 1;
    }
    *((s8 *) (new_var2 + 0x2004)) = 1;
    *((s8 *) (new_var2 + 0x1FFB)) = 1;
    new_var4 = (s32 *) (((s8 *) arg0) + 0x2006);
    *((s16 *) new_var3) = 0;
    *new_var4 = 0;
    D_00468490[0](arg0, var_a1);
    record_character_animation_status_event(1, arg0);
  }
}
