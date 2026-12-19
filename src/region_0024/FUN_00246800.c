#include "m2c_prelude.h"
extern s32 D_0046FE4C;
extern s32 D_00470570;
extern u8 *D_0058D42C[];
void FUN_00246800(u8 *arg0, f32 fparg0, f32 fparg1)
{
  s32 temp_a3;
  s32 var_a2;
  u8 *temp_t5;
  u8 *var_a0;
  u8 *temp_t4;
  u8 *temp_a0;
  u8 *temp_v1;
  u8 *temp_v1_2;
  u8 *temp_t3;
  u8 *temp_t2;
  u8 *new_var2;
  u8 *temp_t0;
  u8 *temp_t1;
  u8 *new_var;
  u8 *temp_a3p;
  u8 *temp_a2;
  u8 *temp_a1;
  u8 *temp_a4;
  f32 temp_f0;
  f32 temp_f6;
  f32 temp_f1;
  f32 temp_f2;
  f32 temp_f3;
  f32 temp_f5;
  f32 temp_f4;
  f32 var_f2;
  temp_a3 = *((s32 *) (arg0 + 0x1350));
  if ((*((s32 *) (arg0 + 0x1CFC))) == 0)
  {
    if (temp_a3 == (-1))
    {
      var_a0 = D_0058D42C[0];
    }
    else
    {
      temp_a0 = (u8 *) (D_00470570 + (temp_a3 * 0x2020));
      temp_v1_2 = temp_a0 + 0x830;
      if ((*((s32 *) (temp_a0 + 0x252C))) == 0x23)
      {
        if ((*((s32 *) (temp_v1_2 + 0xBA4))) != 0)
        {
          var_a2 = 1;
        }
        else
        {
          var_a2 = 0;
        }
      }
      else
      {
        var_a2 = 0;
      }
      temp_v1 = (u8 *) ((D_0046FE4C + (temp_a3 * 0x480)) + (var_a2 * 0x220));
      temp_a0 = temp_v1 + 0x50;
      var_a0 = ((u8 **)(temp_a0 + 0x88))[*((s32 *)(temp_v1 + 0x60))];
    }
    temp_v1_2 = var_a0 + (*((s32 *) (var_a0 + 0xC)));
    temp_t3 = *((u8 **) (temp_v1_2 + 0x28));
    temp_t5 = *((u8 **) (temp_v1_2 + 0x24));
    temp_t2 = *((u8 **) (temp_t3 + 0x28));
    temp_t4 = *((u8 **) (temp_t5 + 0x28));
    temp_t0 = *((u8 **) (temp_t2 + 0x28));
    new_var2 = *((u8 **) (temp_t2 + 0x24));
    new_var = *((u8 **) (temp_t0 + 0x28));
    temp_t1 = new_var2;
    temp_a3p = new_var;
    temp_v1 = *((u8 **) (temp_a3p + 0x28));
    temp_a2 = *((u8 **) (temp_a3p + 0x24));
    temp_a1 = *((u8 **) (temp_v1 + 0x24));
    temp_a4 = *((u8 **) (temp_a1 + 0x24));
    var_f2 = fparg0 / fparg1;
    if (!(fparg0 <= fparg1))
    {
      var_f2 = 1.0f;
    }
    temp_f3 = 1.0f - var_f2;
    *((f32 *) (temp_t5 + 0x5C)) = 155.0f * temp_f3;
    *((f32 *) (temp_t4 + 0x5C)) = 260.0f * temp_f3;
    *((f32 *) (temp_t3 + 0x5C)) = 350.0f * temp_f3;
    temp_f5 = 300.0f * temp_f3;
    *((f32 *) (temp_t2 + 0x74)) = temp_f5;
    *((f32 *) (temp_t2 + 0x78)) = 10.0f * temp_f3;
    temp_f4 = 60.0f * temp_f3;
    *((f32 *) (temp_t2 + 0x7C)) = temp_f4;
    *((f32 *) (temp_t1 + 0x5C)) = 25.0f * temp_f3;
    *((f32 *) (temp_t1 + 0x60)) = 35.0f * temp_f3;
    temp_f2 = 15.0f * temp_f3;
    *((f32 *) (temp_t1 + 0x64)) = temp_f2;
    *((f32 *) (temp_t1 + 0x68)) = temp_f2;
    *((f32 *) (temp_t1 + 0x6C)) = temp_f2;
    *((f32 *) (temp_t1 + 0x70)) = temp_f2;
    temp_f6 = 13.5f * temp_f3;
    *((f32 *) (temp_t0 + 0x70)) = temp_f6;
    *((f32 *) (temp_t0 + 0x74)) = temp_f6;
    *((f32 *) (temp_t0 + 0x78)) = temp_f6;
    *((f32 *) (temp_t0 + 0x7C)) = 1.0f;
    *((f32 *) (temp_t0 + 0x80)) = temp_f6;
    *((f32 *) (temp_t0 + 0x84)) = temp_f6;
    *((f32 *) (temp_t0 + 0x88)) = temp_f6;
    *((f32 *) (temp_t0 + 0x8C)) = 1.0f;
    *((f32 *) (temp_a3p + 0x74)) = temp_f5;
    *((f32 *) (temp_a3p + 0x78)) = 0.5f * (1.0f - var_f2);
    *((f32 *) (temp_a3p + 0x7C)) = temp_f4;
    *((f32 *) (temp_a2 + 0x5C)) = 55.0f * (1.0f - var_f2);
    *((f32 *) (temp_a2 + 0x60)) = 65.0f * (1.0f - var_f2);
    temp_f1 = 24.0f * temp_f3;
    *((f32 *) (temp_a2 + 0x64)) = temp_f1;
    *((f32 *) (temp_a2 + 0x68)) = temp_f1;
    *((f32 *) (temp_a2 + 0x6C)) = temp_f1;
    *((f32 *) (temp_a2 + 0x70)) = temp_f1;
    temp_f0 = 160.0f * temp_f3;
    *((f32 *) (temp_a1 + 0x5C)) = temp_f0;
    *((f32 *) (temp_a4 + 0x5C)) = temp_f0;
  }
}

