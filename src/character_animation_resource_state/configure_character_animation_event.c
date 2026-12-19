#include "m2c_prelude.h"

void FUN_001e9b00(s32, s32, s32, s32, float, float);

void configure_character_animation_event(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_a2;
  s32 new_var;
  s32 var_a3;
  var_a2 = arg2;
  var_a3 = 0;
  if (var_a2 >= 0x3E8)
  {
    var_a3 = arg0 + 0x1AA0;
    var_a2 -= 0x3E8;
  }
  FUN_001e9b00(arg1, var_a2, 0, var_a3, 0.0f, 1.0f);
}

