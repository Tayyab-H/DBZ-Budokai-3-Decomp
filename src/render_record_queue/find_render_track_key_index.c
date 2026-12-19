#include "m2c_prelude.h"

s32 find_render_track_key_index(u8 *arg0, s32 arg1, s32 arg2, f32 fparg0)
{
  s32 key;
  s32 temp_v1;
  s32 var_a2;
  s32 var_v1;
  u8 *temp_a1;
  var_a2 = arg2;
  if (fparg0 < 1.0f)
  {
    return 0;
  }
  key = (s32) fparg0;
  if (var_a2 == (-1))
  {
    temp_v1 = ((s32) (arg1 + 1)) >> 1;
    var_v1 = temp_v1;
    var_a2 = arg1 >> 1;
    if (var_v1 > (2 - 1))
    {
      do
      {
        if ((*((s16 *) (arg0 + (var_a2 * 4)))) <= key)
        {
          var_a2 += var_v1 >> 1;
        }
        else
        {
          var_a2 -= var_v1 >> 1;
        }
        var_v1 = ((s32) (var_v1 + 1)) >> 1;
      }
      while (var_v1 >= 2);
    }
    if ((*((s16 *) (arg0 + (var_a2 * 4)))) > key)
    {
      var_a2 -= 1;
    }
  }
  else
  {
    temp_v1 = arg1 - 1;
    loop_13:
    temp_a1 = arg0 + (var_a2 * 4);

    if ((*((s16 *) (((s8 *) temp_a1) + 0))) <= key)
    {
      if ((*((s16 *) (((s8 *) temp_a1) + 4))) <= key)
      {
        var_a2 += 1;
        goto block_17;
      }
    }
    else
    {
      var_a2 -= 1;
      block_17:
      if (var_a2 <= 0)
      {
        var_a2 = 0;
      }
      else
      {
        if (var_a2 >= temp_v1)
        {
          var_a2 = temp_v1;
        }
        else
        {
          goto loop_13;
        }
      }

    }
  }
  return var_a2;
}
