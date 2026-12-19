#include "m2c_prelude.h"

M2C_UNK FUN_0020a7f0();
M2C_UNK FUN_0020cb90();
M2C_UNK FUN_0020da10();
M2C_UNK FUN_0020f700();
M2C_UNK FUN_0020f870();
M2C_UNK FUN_002185e0();
M2C_UNK FUN_00218610();
M2C_UNK FUN_00244040();
M2C_UNK FUN_002440c0();
M2C_UNK FUN_00247410();
M2C_UNK FUN_00247500();
M2C_UNK memset_001258f8();
extern u8 *D_0046FDCC;
extern u8 *D_00568B90[32];
extern s32 D_00568B94[];
extern u8 *D_00568C10[32];
extern u8 **D_00568C14[];

void FUN_00215c10(void)
{
  s32 temp_v0;
  u8 *var_s0;
  u8 *var_s0_2;
  var_s0 = D_00568B90[0];
  if (var_s0 != (u8 *)D_00568C10)
  {
    do
    {
      if ((((u64) (((s64) (*((s16 *) (((s8 *) var_s0) + 0x1E)))) << 0x20)) >> 0x20) != 0)
      {
        *((s32 *) (((s8 *) var_s0) + 8)) = -1;
        temp_v0 = *((s32 *) (((s8 *) var_s0) + 0xC));
        if (temp_v0 > 0)
        {
          ((M2C_UNK (*)(u8 *)) temp_v0)(var_s0);
        }
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0));
    }
    while (var_s0 != (u8 *)D_00568C10);
  }
  var_s0_2 = D_00568B90[0];
  if (var_s0_2 != (u8 *)D_00568C10)
  {
    do
    {
      if ((*((s32 *) (((s8 *) var_s0_2) + 8))) == (-1))
      {
        FUN_0020cb90(var_s0_2);
      }
      var_s0_2 = *((u8 **) (((s8 *) var_s0_2) + 0));
    }
    while (var_s0_2 != (u8 *)D_00568C10);
  }
  FUN_0020f700(-1);
  FUN_0020a7f0(-1);
  FUN_002185e0();
  FUN_00244040();
  FUN_00247410();
  memset_001258f8(D_0046FDCC, 0, 0xA0);
  memset_001258f8(D_00568B90, 0, 0x80);
  memset_001258f8(D_00568C10, 0, 0x80);
  D_00568B94[0] = 0;
  D_00568B90[0] = (u8 *)D_00568C10;
  D_00568C14[0] = D_00568B90;
  D_00568C10[0] = 0;
  FUN_0020f870(-1);
  FUN_0020da10(-1);
  FUN_00218610();
  FUN_002440c0();
  FUN_00247500();
}
