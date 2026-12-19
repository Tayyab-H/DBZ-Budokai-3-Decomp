#include "m2c_prelude.h"

s32 FUN_002ca7d0(u8 *arg0, u8 *arg1)
{
  s32 var_t1;
  s32 temp_t0;
  s16 *var_a1;
  s16 *temp_a3;
  s16 temp_v1;

  var_t1 = *((s32 *) (arg0 + 0x400));
  temp_t0 = *((s32 *) (arg0 + 0x3FC));
  var_a1 = (s16 *) arg1;
  if (var_t1 != temp_t0)
  {
    do
    {
      var_t1 = (var_t1 + 1) & 0x1F;
      temp_a3 = *((s16 **) (arg0 + var_t1 * 0x10 + 0x204));
      if (temp_a3 == 0)
      {
        break;
      }
      temp_v1 = var_a1[0];
      if (temp_v1 == -1 && var_a1[1] == -1)
      {
        break;
      }
      if (temp_v1 == temp_a3[0] && var_a1[1] == temp_a3[1])
      {
        var_a1 += 2;
      }
      else
      {
        var_a1 = 0;
        break;
      }
    } while (var_t1 != temp_t0);
  }
  if (var_a1 != 0 && var_a1[0] == 0 && var_a1[1] == 0 && var_t1 == temp_t0)
  {
    temp_a3 = (s16 *) (var_t1 * 0x10);
    return *((s32 *) (((s8 *) ((u8 *) temp_a3 + (s32) arg0)) + 0x200));
  }
  return 0;
}
