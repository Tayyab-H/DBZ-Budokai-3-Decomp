#include "m2c_prelude.h"

s32 is_phase_in_window_centered_at_180(s32 arg0, f32 fparg0)
{
  f32 new_var[2];
  new_var[0] = (0, ((f32) arg0) / 65536.0f);
  new_var[0] = (0, 360.0f * new_var[0]);
  new_var[1] = 0.5f * fparg0;
  if ((!(new_var[0] <= (180.0f - new_var[1]))) && (new_var[0] < (180.0f + new_var[1])))
  {
    return 1;
  }
  return 0;
}



