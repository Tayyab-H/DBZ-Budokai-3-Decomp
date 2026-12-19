#include "m2c_prelude.h"

void clamp_character_animation_value_category(void *arg0)
{
  s8 *new_var;
  f32 var_f1;
  new_var = (s8 *) arg0;
  var_f1 = *((f32 *) (new_var + 0x17E4));
  if (var_f1 > 1000.0f)
  {
    var_f1 = 1000.0f;
  }
  else
  {
    var_f1 = var_f1 < 0.0f ? 0.0f : var_f1;
  }
  *((f32 *) (new_var + 0x17E4)) = var_f1;
  var_f1 = *((f32 *) (new_var + 0x17E4));
  if (var_f1 <= 300.0f)
  {
    *((s32 *) (new_var + 0x17EC)) = 0;
  }
  else
  {
    if (var_f1 <= 600.0f)
    {
      *((s32 *) (new_var + 0x17EC)) = 1;
    }
    else
    {
      *((s32 *) (new_var + 0x17EC)) = 2;
    }
  }
}

