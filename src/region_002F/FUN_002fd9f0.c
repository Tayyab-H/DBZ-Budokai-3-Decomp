#include "m2c_prelude.h"

u32 advance_pseudorandom_state();
extern s16 D_0046B5B0[];

s16 FUN_002fd9f0(u64 arg0)
{
  u32 var_a1;
  int var_a0_2;
  u32 var_s1;
  u64 temp_s0;
  int new_var;
  u64 var_a0;
  var_a0 = arg0;
  var_s1 = 0;
  temp_s0 = var_a0;
  if (var_a0 != 0)
  {
    temp_s0 = var_a0;
    do
    {
      if (var_a0 & 1)
      {
        var_s1 += 1;
      }
      var_a0 = var_a0 >> 1;
    }
    while (var_a0 != 0);
  }
  var_a0 = var_a0 >> 1;
  if (var_s1 == 0)
  {
    if (var_a0)
    {
      return 0;
    }
    else
    {
      ;
      return 0;
    }
  }
  var_a0 = 1;
  var_a0_2 = 0;
  var_a1 = advance_pseudorandom_state(0x20) % var_s1;
  var_a0_2 = 0;
  if (!(0 > ((s32) var_a1)))
  {
    do
    {
      if (!(temp_s0 & (var_a0 << var_a0_2)))
      {
        var_a1 += 1;
      }
      var_a0_2 += 1;
    }
    while (((s32) var_a1) >= var_a0_2);
  }
  return D_0046B5B0[var_a1];
}





