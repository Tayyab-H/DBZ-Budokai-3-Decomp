#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_001b1c00 (.L001B1E60). */

M2C_UNK FUN_001abd30();
M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK enqueue_character_animation_state_value();
s32 is_character_resource_context_ready();
M2C_UNK record_character_animation_status_event();
M2C_UNK reset_character_animation_action_state();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern M2C_UNK D_00468460[];

void FUN_001b1c00(u8 *arg0)
{
  s16 temp_a0;
  s32 temp_a0_2;
  s32 temp_s1;
  s8 *new_var;
  s32 var_a1;
  
  s32 var_v0;
  f32 *new_var2;
  s8 *new_var3;
  s32 var_v1;
  u8 *temp_v1;
  u8 *temp_v1_2;
  new_var = (s8 *) arg0;
  advance_character_frame_state_with_unit_scale(arg0, 0);
  temp_a0 = *((s16 *) (new_var + 0xCB4));
  if (temp_a0 != 2)
  {
    var_a1 = 1;
    switch (temp_a0)
    {
      case 0:
        if ((*((s32 *) (new_var + 0xC64))) != 0)
      {
        *((s32 *) (new_var + 0xB70)) = (s32) ((*((s32 *) (new_var + 0xB70))) + 8);
        reset_character_animation_action_state(arg0);
        *((s16 *) (new_var + 0xCB4)) = 1;
      }
        break;

      case 1:
        if ((*((s32 *) (new_var + 0xC68))) >= 3)
      {
        temp_s1 = *((s32 *) (new_var + 0xBA8));
        temp_a0_2 = *((s32 *) (((s8 *) (temp_s1 * 4) + (s32)arg0) + 0x1DB8));
        if (temp_a0_2 == 0)
        {
          var_a1 = 1;
        }
        else
        {
          var_a1 = (is_character_resource_context_ready(temp_a0_2) != 0) ? 2 : 0;
        }
        if (var_a1 == 0)
        {
          var_a1 = 0;
        }
        else
        {
          temp_v1 = arg0 + (temp_s1 * 0x1C);
          new_var3 = (s8 *) (temp_v1 + 0x1DF8);
          new_var3 = new_var3 + 0x14;
          if (((*((s32 *) (((s8 *) temp_v1) + 0x1DF8))) == 0) && ((temp_v1_2 = *((u8 **) new_var3), temp_v1_2 != ((void *) 0))))
          {
            var_v1 = *((s16 *) (temp_v1_2 + 4)) == 3 ? 2 : 0;
          }
          else
          {
            var_v1 = 1;
          }
          if (var_v1 == 0)
          {
            var_a1 = 0;
          }
          else
          {
            var_a1 = var_v1 < var_a1 ? var_a1 : var_v1;
          }
        }
        if (var_a1 != 0)
        {
          *((s32 *) (new_var + 0xB70)) = (s32) ((*((s32 *) (new_var + 0xB70))) + 8);
          reset_character_animation_action_state(arg0);
          *((s16 *) (new_var + 0xCB4)) = 2;
          return;
        }
      }
        break;

    }

  }
  else
  {
    ;
    if ((*((s32 *) (new_var + 0xC64))) != 0)
    {
      *((s32 *) (new_var + 0x1864)) = 1;
      if (((*((s8 *) (new_var + 0x1FF9))) != 0) && ((((*((f32 *) (new_var + 0x44))) - (*((f32 *) (((s8 *) (*((u8 **) (new_var + 0xBB4)))) + 0xC)))) - (*(&(*((f32 *) (new_var + 0x1844)))))) <= 0.0f))
      {
        *((s8 *) (new_var + 0x1FF9)) = 0;
        *((s32 *) (new_var + 0x1864)) = (s32) ((*((s32 *) (new_var + 0x1864))) | 8);
      }
      set_character_animation_transform(arg0);
      if ((((*((s16 *) (new_var + 0x13A4))) + 1) - 1) > (0 - 1))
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
      *((s8 *) (new_var + 0x2004)) = 1;
      *((s8 *) (new_var + 0x1FFB)) = 1;
      if (var_v0 != 0xF)
      {
        *((s16 *) (new_var + 0xCB6)) = 0;
      }
      *((s8 *) (new_var + 0x2006)) = 0;
      ((M2C_UNK (*)()) (*((s32 *) ((temp_v1 = &(*D_00468460)) + (var_v0 * 4)))))(arg0);
      record_character_animation_status_event(1, arg0);
      FUN_001abd30(arg0 + 0x1360);
      enqueue_character_animation_state_value(arg0, -2);
    }
  }
}







