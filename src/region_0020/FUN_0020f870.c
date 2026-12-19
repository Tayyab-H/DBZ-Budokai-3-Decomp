#include "m2c_prelude.h"

M2C_UNK FUN_0020abb0();
M2C_UNK FUN_00246d20();
M2C_UNK initialize_identity_matrix();
M2C_UNK memset_001258f8();
extern s8 D_00568C90[];

void FUN_0020f870(s32 arg0)
{
  s32 var_s1;
  s8 *temp_s0;
  if (arg0 == (-1))
  {
    var_s1 = 0;
    temp_s0 = D_00568C90;
    do
    {
      memset_001258f8(temp_s0, 0, 0x2140);
      initialize_identity_matrix(temp_s0 + 0x40);
      var_s1 += 1;
      *((s32 *) (temp_s0 + 0x30)) = 0x3F800000;
      *((s32 *) (temp_s0 + 0x34)) = 0x3F800000;
      *((s32 *) (temp_s0 + 0x38)) = 0x3F800000;
      *((s32 *) (temp_s0 + 0x3C)) = 0x3F800000;
      *((s32 *) (temp_s0 + 0x2128)) = 0x3F800000;
      *((s32 *) (temp_s0 + 0x2130)) = 0x3F800000;
      temp_s0 += 0x2140;
    }
    while (var_s1 < 0x10);
    FUN_0020abb0();
    FUN_00246d20();
    return;
  }
  temp_s0 = D_00568C90 + (arg0 * 0x2140);
  memset_001258f8(temp_s0, 0, 0x2140);
  initialize_identity_matrix(temp_s0 + 0x40);
  *((s32 *) (temp_s0 + 0x30)) = 0x3F800000;
  *((s32 *) (temp_s0 + 0x34)) = 0x3F800000;
  *((s32 *) (temp_s0 + 0x38)) = 0x3F800000;
  *((s32 *) (temp_s0 + 0x3C)) = 0x3F800000;
  *((s32 *) (temp_s0 + 0x2128)) = 0x3F800000;
  *((s32 *) (temp_s0 + 0x2130)) = 0x3F800000;
}







