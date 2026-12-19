#include "m2c_prelude.h"

extern s8 D_004703F4;
extern f32 D_00470710;

void set_render_animation_time_scale(f32 fparg0)
{
  f32 var_v1;
  var_v1 = 0.0f;
  if (fparg0 != var_v1)
  {
    D_00470710 = fparg0;
    return;
  }
  if (D_004703F4 == 3)
  {
    D_00470710 = 1.2f;
    return;
  }
  else
  {
    D_00470710 = 1.0f;
    return;
  }
}


