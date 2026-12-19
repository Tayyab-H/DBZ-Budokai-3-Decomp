#include "m2c_prelude.h"

M2C_UNK FUN_001abd30();
M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
M2C_UNK reset_character_animation_word_queue();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern M2C_UNK D_00468460[];

void FUN_001b9b00(u8 *arg0)
{
  s32 var_s0;
  var_s0 = 0;
  advance_character_frame_state_with_unit_scale(arg0, 0);
  if (*(f32 *)(arg0 + 0xC60) <= 20.0f)
  {
    *(u16 *)(arg0 + 0xCB2) = 1;
    if (*(s8 *)(arg0 + 0x2010) != 0)
      *(u16 *)(arg0 + 0xCB2) |= 0x8000;
    if (*(s8 *)(arg0 + 0x2011) != 0)
      *(u16 *)(arg0 + 0xCB2) |= 0x4000;
    *(s8 *)(arg0 + 0x1FFD) = 0;
    if ((*(s16 *)(arg0 + 0x13A4) + 1) - 1 > (0 - 1))
      var_s0 = select_character_render_action_callback(arg0);
    else
      var_s0 = select_character_render_callback_from_animation_state(arg0);
    switch (var_s0) {
    case 6: case 0xB: case 7: case 8: break;
    default: var_s0 = 0;
    }
  }
  if (*(s32 *)(arg0 + 0xC64) != 0 || var_s0 != 0)
  {
    reset_character_animation_word_queue(arg0);
    *(s32 *)(arg0 + 0x1864) = 1;
    set_character_animation_transform(arg0);
    if (var_s0 == 0)
      *(s16 *)(arg0 + 0xCB4) = 1;
    else
      *(s16 *)(arg0 + 0xCB4) = 0;
    *(s8 *)(arg0 + 0x2004) = 1;
    *(s8 *)(arg0 + 0x1FFB) = 1;
    if (var_s0 != 0xF)
      *(s16 *)(arg0 + 0xCB6) = 0;
    *(s8 *)(arg0 + 0x2006) = 0;
    ((M2C_UNK (*)()) D_00468460[var_s0])(arg0);
    record_character_animation_status_event(1, arg0);
    FUN_001abd30(arg0 + 0x1360);
  }
}
