#include "m2c_prelude.h"

M2C_UNK FUN_002f84a0();
void FUN_002f85d0(u8 *wheel);
void FUN_002f8710(u8 *wheel);
M2C_UNK FUN_002f8de0();
extern M2C_UNK D_002F91B0[];
extern void FUN_002f9060();

void FUN_002f92f0(u8 *arg0, s64 arg1, s32 arg2)
{
  M2C_UNK *var_v1_3;
  s32 var_a0;
  s8 *new_var4;
  s32 var_a0_2;
  s64 temp_v0;
  float new_var2;
  float new_var6;
  float new_var7;
  s8 *new_var5;
  s8 *new_var;
  u8 *temp_s0;
  u8 *var_v1;
  float new_var3;
  u8 *var_v1_2;
  s8 *new_var8;
  temp_v0 = ((s64) (arg1 << 0x30)) >> 0x30;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  switch (temp_v0)
  {
    case 1:
      FUN_002f8710(temp_s0);
      break;

    case 2:
      FUN_002f85d0(temp_s0);
      break;

    case 3:
      FUN_002f8710(temp_s0);
      var_a0 = 0;
      new_var6 = 0.5f;
      new_var = (s8 *) temp_s0;
      new_var = new_var + 0xC;
      new_var3 = 2.0f;
      if (0 < (*((s8 *) new_var)))
    {
      var_v1 = temp_s0;
      do
      {
        var_a0 += 1;
        *((s16 *) (((s8 *) var_v1) + 0x46)) = (s16) (((f32) (*((s16 *) (((s8 *) var_v1) + 0x46)))) * new_var3);
        var_v1 += 0x1C;
      }
      while (var_a0 < (*((s8 *) new_var)));
    }
      *((f32 *) (((s8 *) temp_s0) + 0x20)) = (f32) ((*((f32 *) (((s8 *) temp_s0) + 0x20))) * new_var6);
      break;

    case 4:
      FUN_002f85d0(temp_s0);
      new_var2 = 2.0f;
      var_a0_2 = 0;
      new_var5 = (s8 *) temp_s0;
      if (0 < (*((s8 *) (((s8 *) temp_s0) + 0xC))))
    {
      var_v1_2 = temp_s0;
      ;
      do
      {
        var_a0_2 += 1;
        *((s16 *) (((s8 *) var_v1_2) + 0x46)) = (s16) (((f32) (*((s16 *) (((s8 *) var_v1_2) + 0x46)))) * new_var2);
        var_v1_2 += 0x1C;
      }
      while (var_a0_2 < (*((s8 *) (new_var5 + 0xC))));
    }
      *((f32 *) (((s8 *) temp_s0) + 0x20)) = (f32) ((*((f32 *) (((s8 *) temp_s0) + 0x20))) * (new_var7 = 0.5f));
      break;

    case 5:
      FUN_002f84a0(temp_s0, 0x26);
      break;

    case 6:
      FUN_002f84a0(temp_s0, arg2);
      break;

  }

  FUN_002f8de0(temp_s0);
  new_var8 = (s8 *) (((s8 *) temp_s0) + 0xA);
  if (!((*((f32 *) (((s8 *) temp_s0) + 0x20))) <= 0.0f))
  {
    temp_s0[0xA] = 2;
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = (&FUN_002f9060 == 0) ? (0) : ((M2C_UNK *) &FUN_002f9060);
  }
  else
  {
    temp_s0[0xA] = 1;
    var_v1_3 = D_002F91B0;
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = (var_v1_3 == 0) ? (0) : (var_v1_3);
  }
}




