#include "m2c_prelude.h"

M2C_UNK FUN_0020a7f0();
M2C_UNK FUN_0020cb90();
M2C_UNK FUN_00218440();
M2C_UNK memset_001258f8();
extern u8 *D_00568B90[0x40];
extern M2C_UNK D_00568C10[];

void FUN_00215990(s64 arg0)
{
  s8 *new_var;
  u8 sp30[0x2C];
  s32 temp_v0;
  s64 new_var3;
  s64 temp_s0;
  short new_var2;
  u8 *var_s0;
  u8 *var_s1;
  var_s1 = D_00568B90[0];
  if (var_s1 != (&(*D_00568C10)))
  {
    temp_s0 = (s16)arg0;
    do
    {
      if (((temp_s0 == (-1)) || ((new_var2 = *((s16 *) (((s8 *) var_s1) + 0x1C))) == (new_var3 = temp_s0))) && ((*((s16 *) (((s8 *) var_s1) + 0x1E))) & (~0x800)))
      {
        new_var = (s8 *) var_s1;
        *((s32 *) (new_var + 8)) = -1;
        temp_v0 = *((s32 *) (new_var + 0xC));
        if (temp_v0 > 0)
        {
          ((M2C_UNK (*)(u8 *)) temp_v0)(var_s1);
        }
      }
      var_s1 = *((u8 **) (((s8 *) var_s1) + 0));
    }
    while (var_s1 != (&(*D_00568C10)));
  }
  var_s0 = D_00568B90[0];
  if (var_s0 != (&(*D_00568C10)))
  {
    do
    {
      if ((*((s32 *) (((s8 *) var_s0) + 8))) == (-1))
      {
        FUN_0020cb90(var_s0);
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0));
    }
    while (var_s0 != (&(*D_00568C10)));
  }
  memset_001258f8(sp30, 0, 0x2C);
  FUN_00218440(0x10, sp30);
  FUN_0020a7f0(-1);
}






