#include "dialog_tcb.h"
void FUN_0027d820();
void FUN_0027ee70();
void FUN_0028df20();
void FUN_0028dfc0(s32,s32,s32,s32,s32,s32,s32,s32,s64);
extern s8 D_004B4B59[];
extern u8 D_0058F664[], D_0058F666[], D_0058F668[], D_0058F669[];
extern u8 D_0058F66E[], D_0058F66F[], D_0058F670[], D_0058F671[];
void FUN_002800f0(u8 *arg0)
{
  u8 *temp_s5;
  u8 var_s4;
  u8 var_s3;
  u8 var_s2;
  u8 var_s1;
  u8 var_s0;
  u8 *temp_a1 = arg0 + 0x30;
  temp_s5 = *(u8 **)(arg0 + 0x38);
  switch (*((s8 *) (arg0 + 0x35)))
  {
    case 0:
      var_s4 = 2;
      var_s4 &= 0xFF;
      *D_004B4B59 = 1;
      var_s2 = 1;
      var_s2 &= 0xFF;
      var_s3 = 11;
      var_s1 = 0;
      break;

    case 1:
      var_s4 = 2;
      var_s4 &= 0xFF;
      var_s2 = 1;
      var_s2 &= 0xFF;
      *D_004B4B59 = 0;
      var_s3 = 5;
      var_s1 = var_s4;
      break;

    case 2:
      *D_004B4B59 = 2;
      var_s1 = 2;
      var_s1 &= 0xFF;
      var_s4 = 12;
      var_s3 = 5;
      var_s2 = 0;
      break;

    case 3:
      *D_004B4B59 = 3;
      var_s4 = 6;
      var_s3 = 15;
      var_s2 = 0;
      var_s1 = 0;
      break;

  }

  switch (*((s8 *) (temp_a1 + 4)))
  {
    case 0:
      var_s0 = 2;
      break;

    case 1:
      var_s0 = 4;
      break;

  }

  FUN_0027d820(0);
  *((u8 **) (temp_s5 + 0)) = FUN_0027e2d0(var_s0, var_s4, var_s2, -1, *D_0058F664, *D_0058F668, *D_0058F66E, *D_0058F670);
  *((u8 **) (temp_s5 + 4)) = FUN_0027e2d0(var_s0, var_s3, var_s1, -1, *D_0058F666, *D_0058F669, *D_0058F66F, *D_0058F671);
  FUN_0027ee70(temp_s5);
  FUN_0028df20();
  FUN_0028dfc0(6, 0, 0, 0, 0, 0, 0, 0, 31);
  *((s8 *) (temp_s5 + 0x3D)) = 1;
  *((s8 *) (temp_s5 + 0x3C)) = 0;
  *((s32 *) (temp_s5 + 0x44)) = 0;
}

