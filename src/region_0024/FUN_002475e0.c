#include "m2c_prelude.h"

s32 queue_file_read_by_id(s32, s32, s32);
extern s32 D_00451970[];
extern u8 *D_0046FE4C;
extern u8 *D_00470570;
extern u8 D_0058CAA0[];

s32 FUN_002475e0(u8 *arg0)
{
  s32 *new_var[2];
  s32 spB0;
  s32 temp_fp;
  s32 var_s3;
  s32 var_s5;
  u8 *var_s6;
  s32 var_s7;
  u8 *temp_s2;
  u8 *temp_s1;
  s32 temp_a0;
  s32 temp_v0;
  u8 *temp_s0_2;
  s32 index;
  temp_v0 = queue_file_read_by_id(0x1F7, 0, 1);
  var_s3 = 0;
  var_s5 = 0;
  var_s6 = D_0058CAA0;
  var_s7 = 0;
  *((s32 *) (D_0046FE4C + 0x99C)) = temp_v0;
  do
  {
    temp_s2 = (D_00470570 + var_s5) + 0x830;
    temp_fp = *((s16 *) (arg0 + 0x20));
    new_var[0] = &D_00451970[temp_fp];
    new_var[1] = D_0046FE4C;
    new_var[1] = (s32 *)((u8 *)new_var[1] + var_s7 + 0x50);
    temp_s1 = var_s6 + 0x10;
    temp_a0 = *new_var[0];
    if (temp_a0 != (-1))
    {
      *((s32 *) new_var[1]) = queue_file_read_by_id(temp_a0, 0, 1);
      *((s32 *) ((u8 *)new_var[1] + 0x14)) = 0;
      spB0 = *((volatile s32 *) new_var[1]);
    }
    else
    {
      spB0 = 0;
    }
    *((s16 *) (temp_s1 + 0x2E)) = 0;
    if (((*((s32 *) (temp_s2 + 0x1CFC))) == 0x23) && (((s16) temp_fp) != 0x23))
    {
      index = *((s32 *) (temp_s2 + 0x1350));
      temp_a0 = *new_var[0];
      index *= 0x480;
      temp_s0_2 = (index + D_0046FE4C) + 0x270;
      if (temp_a0 != (-1))
      {
        *((s32 *) temp_s0_2) = queue_file_read_by_id(temp_a0, 0, 1);
        *((s32 *) (temp_s0_2 + 0x14)) = 0;
      }
      *((s16 *) (temp_s1 + 0x2E)) = 1;
    }
    var_s3++;
    var_s5 += 0x2020;
    var_s6 += 0x480;
    arg0 += 0x50;
    var_s7 += 0x480;
  }
  while (var_s3 < 2);
  return spB0;
}

