#include "m2c_prelude.h"

M2C_UNK FUN_0020a7f0();
M2C_UNK FUN_0020cb90();
M2C_UNK FUN_0020f700();
M2C_UNK FUN_002185e0();
M2C_UNK FUN_00244040();
M2C_UNK FUN_00247410();
extern u8 *D_00568B90[];
extern M2C_UNK D_00568C10[];

void FUN_00215b20(void)
{
  s32 temp_v0;
  u8 *var_s0;
  u8 *var_s0_2;
  var_s0 = D_00568B90[0];
  if (var_s0 != (&(*D_00568C10)))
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
    while (var_s0 != (&(*D_00568C10)));
  }
  var_s0_2 = D_00568B90[0];
  if (var_s0_2 != (&(*D_00568C10)))
  {
    do
    {
      if ((*((s32 *) (((s8 *) var_s0_2) + 8))) == (-1))
      {
        FUN_0020cb90(var_s0_2);
      }
      var_s0_2 = *((u8 **) (((s8 *) var_s0_2) + 0));
    }
    while (var_s0_2 != (&(*D_00568C10)));
  }
  FUN_0020f700(-1);
  FUN_0020a7f0(-1);
  FUN_002185e0();
  FUN_00244040();
  FUN_00247410();
}


