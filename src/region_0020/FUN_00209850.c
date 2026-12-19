#include "m2c_prelude.h"

M2C_UNK multiply_quaternion_xyzw();

void FUN_00209850(void *arg0, s32 arg1)
{
  void **var_s3;
  s8 *new_var;
  void *temp_a0;
  s32 temp_a0_2;
  void *temp_a0_3;
  s32 temp_v1;
  void *temp_s0_2;
  void *var_s1;
  unsigned int new_var2;
  temp_a0 = ((u8 *) arg0) + 0x20;
  multiply_quaternion_xyzw(temp_a0, temp_a0, arg1);
  var_s1 = *((void **) (((s8 *) var_s1) + 0));
  var_s1 = *((void **) (((s8 *) arg0) + 0x30));
  if (var_s1 != ((void *) 0))
  {
    void *temp_s0;
    do
    {
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      if (((*((s32 *) (((s8 *) temp_s0) + 8))) & 0x2000) && (!((*((s32 *) (((s8 *) (*((void **) (((s8 *) temp_s0) + 0x14)))) + 8))) & 0x08000000)))
      {
        temp_v1 = *((s32 *) (((s8 *) temp_s0) + 0x20));
        if (temp_v1 != 0)
        {
          temp_a0_2 = temp_v1 + 0x30;
          multiply_quaternion_xyzw(temp_a0_2, temp_a0_2, arg1);
          temp_s0_2 = temp_a0_3;
        }
        if (*((s32 *) (((s8 *) temp_s0) + 0x4C)))
        {
          var_s3 = *((void ***) (((s8 *) temp_s0) + 0x3C));
          temp_s0_2 = ((u8 *) temp_s0) + 0x44;
          temp_a0_3 = ((u8 *) var_s3) + 0x30;
          if (var_s3 != temp_s0_2)
          {
            do
            {
              multiply_quaternion_xyzw(((u8 *) var_s3) + 0x30, ((u8 *) var_s3) + 0x30, arg1);
              var_s3 = *var_s3;
            }
            while (var_s3 != temp_s0_2);
          }
        }
      }
      var_s1 = *((void **) (((s8 *) var_s1) + 0));
    }
    while (var_s1 != ((void *) 0));
  }
}




