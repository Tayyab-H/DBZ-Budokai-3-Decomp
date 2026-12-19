#include "m2c_prelude.h"

void sort_render_queue_by_integer_key(u8 *arg0, s32 arg1)
{
  int new_var;
  s32 var_t2;
  s32 temp_f0;
  s32 var_t0;
  s32 temp_f0_2;
  s32 var_t3;
  s32 temp_a2;
  u8 *var_a0;
  u8 *var_a1;
  u8 *var_v1;
  var_a0 = arg0;
  new_var = (arg1 - ((s32) var_a0)) >> 3;
  var_t3 = new_var;
  if (var_t3 != 0)
  {
    do
    {
      var_t2 = var_t3;
      temp_f0 = (s32) (*((f32 *) (var_a0 + 4)));
      temp_a2 = *((s32 *) var_a0);
      var_a1 = var_a0;
      var_v1 = var_a0 + 8;
      var_t3 -= 1;
      var_t0 = temp_f0;
      do
      {
        temp_f0_2 = (s32) (*((f32 *) (var_v1 + 4)));
        var_t2 -= 1;
        if (var_t0 < temp_f0_2)
        {
          var_t0 = temp_f0_2;
          var_a1 = var_v1;
        }
        var_v1 += 8;
      }
      while (var_t2 != 0);
      *((f32 *) (var_a0 + 4)) = (f32) var_t0;
      *((s32 *) var_a0) = *((s32 *) var_a1);
      *((f32 *) (var_a1 + 4)) = (f32) temp_f0;
      var_a0 += 8;
      *((s32 *) var_a1) = temp_a2;
    }
    while (var_t3 != 0);
  }
}

