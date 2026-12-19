#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
extern s32 D_005C2050[4];

void FUN_002cd810(void)
{
  s32 temp_a0;
  s32 var_s1;
  s32 *var_s0;
  var_s1 = 0;
  var_s0 = D_005C2050;
  do
  {
    temp_a0 = *var_s0;
    if (temp_a0 != 0)
    {
      retire_tcb_record(temp_a0);
    }
    var_s1 += 1;
    *var_s0 = 0;
    var_s0++;
  }
  while (var_s1 < 4);
}





