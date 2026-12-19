#include "m2c_prelude.h"

s32 FUN_002a0830(s32 a0, s32 a1, s32 a2, s32 a3);
s32 FUN_002a1340();
s32 FUN_002a1360(s32 a0);

s32 FUN_002a3ff0(void *arg0, void *arg1)
{
  s32 temp_v0_2;
  s32 var_s2;
  s32 var_s3;
  s32 var_s1;
  s32 var_s0;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  var_s3 = *((s32 *) (((s8 *) temp_v0) + 8));
  var_s2 = *((s32 *) (((s8 *) temp_v0) + 0xC));
  var_s1 = *((s32 *) (((s8 *) temp_v0) + 4));
  var_s0 = *((s32 *) (((s8 *) temp_v0) + 0));
  if (FUN_002a1360(var_s3) != 0)
  {
    temp_v0_2 = FUN_002a1340();
    if ((var_s0 >= 0) && (temp_v0_2 < 0))
    {
      var_s0 -= temp_v0_2;
    }
    else
    {
      if ((var_s1 >= 0) && (temp_v0_2 > 0))
      {
        var_s1 += temp_v0_2;
      }
    }
  }
  FUN_002a0830(var_s2, var_s3, var_s1, var_s0);
  return 1;
}






