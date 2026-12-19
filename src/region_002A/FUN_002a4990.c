#include "m2c_prelude.h"

M2C_UNK FUN_002a10f0();
s32 FUN_002a1390();
s32 FUN_002a13a0();

volatile short FUN_002a4990(void)
{
  unsigned int temp_s0;
  s32 var_s3;
  s32 var_s2;
  s32 new_var;
  int new_var2;
  s32 temp_s1;
  temp_s1 = FUN_002a13a0();
  temp_s0 = FUN_002a1390();
  var_s3 = 0;
  new_var2 = temp_s0;
  if (0 < temp_s1)
  {
    new_var = temp_s1;
    do
    {
      var_s2 = 0;
      if (0 < new_var2)
      {
        temp_s1 = new_var2;
        do
        {
          FUN_002a10f0(var_s3, var_s2);
          var_s2 += 1;
        }
        while (var_s2 < new_var2);
      }
      var_s2 = 1;
      var_s3 += var_s2;
    }
    while (var_s3 < new_var);
  }
  var_s3 = 0;
  return 1;
}






