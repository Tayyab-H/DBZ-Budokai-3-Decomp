#include "m2c_prelude.h"
M2C_UNK queue_from_spr_dma_transfer();
M2C_UNK queue_to_spr_dma_transfer();
volatile unsigned int FUN_0012f040(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_s3;
  s32 temp_s0;
  s32 var_s2;
  s32 var_s1;
  u32 var_s0;
  int new_var;
  var_s3 = arg0;
  var_s2 = arg1;
  var_s1 = arg2;
  while (var_s1 != 0)
  {
    new_var = var_s1;
    if (var_s1 > 0x400)
    {
      var_s0 = 0x400;
    }
    else
    {
      var_s0 = new_var;
    }
    temp_s0 = var_s0;
    queue_to_spr_dma_transfer(0, var_s2, temp_s0, 1);
    queue_from_spr_dma_transfer(var_s3, 0, var_s0, 1);
    var_s1 -= var_s0;
    temp_s0 = var_s0 << 4;
    var_s0 = temp_s0;
    var_s2 += var_s0;
    var_s3 += var_s0;
  }

  return var_s3;
}


