#include "m2c_prelude.h"

extern u8 *D_004707FC;

s32 FUN_0026ff30(void)
{
  s32 temp_a0;
  s32 var_t2;
  s32 var_t1;
  s32 *new_var;
  s32 temp_a0_2;
  s32 temp_a3;
  s32 var_a0;
  u32 *temp_a2;
  u8 *var_v1;
  s8 *new_var2;
  var_t1 = 0x2F;
  temp_a3 = *((s32 *) (((s8 *) D_004707FC) + 0x50));
  temp_a2 = D_004707FC + 0x5DC;
  var_t2 = *((s32 *) (((s8 *) D_004707FC) + 0x698));
  temp_a0 = *(temp_a2 + temp_a3);
  if (temp_a0 < ((*((s32 *) (((s8 *) D_004707FC) + 0x4C))) + (*((s32 *) (((s8 *) D_004707FC) + 0x48)))))
  {
    var_t2 = temp_a0;
    var_t1 = temp_a3;
  }
  else
  {
    var_a0 = temp_a3 - 1;
    if (var_a0 >= 0)
    {
      var_v1 = D_004707FC + (var_a0 * 4);
      loop_5:
      if ((*((s32 *) (((s8 *) var_v1) + 0x5DC))) >= 0)
      {
        var_t2 = *(temp_a2 + var_a0);
        var_t1 = var_a0;
      }
      else
      {
        var_a0 -= 1;
        var_v1 -= 4;
        if (var_a0 < 0)
        {
        }
        else
        {
          goto loop_5;
        }
      }

    }
  }
  new_var = (s32 *) (((s8 *) D_004707FC) + 0x50);
  if (var_t2 >= 0)
  {
    *new_var = var_t1;
    temp_a0_2 = *((s32 *) (((s8 *) D_004707FC) + 0x58));
    temp_a3 = var_t2 + 9;
    if (temp_a0_2 < temp_a3)
    {
      *((s32 *) (((s8 *) D_004707FC) + 0x4C)) = (s32) (temp_a0_2 - 9);
      *((s32 *) (((s8 *) D_004707FC) + 0x48)) = (s32) (var_t2 - (*((s32 *) (((s8 *) D_004707FC) + 0x4C))));
    }
    else
    {
      *((s32 *) (((s8 *) D_004707FC) + 0x4C)) = var_t2;
      new_var2 = ((s8 *) D_004707FC) + 0x48;
      *((s32 *) new_var2) = 0;
    }
    return 1;
    *((s32 *) new_var2) = 0;
  }
  return 0;
}





