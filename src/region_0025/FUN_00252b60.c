#include "m2c_prelude.h"

u8 * FUN_00246ca0();
M2C_UNK memset_001258f8();
s32 strncmp_00127e88();
extern M2C_UNK D_0046AE20[];
extern s32 D_0046FE54;

void FUN_00252b60(void)
{
  s32 var_s2;
  u8 *temp_s1;
  int var_s0;
  u8 *temp_v0;
  var_s2 = 0;
  memset_001258f8(D_0046FE54, var_s2, 0x68);
  var_s2 = 0;
  var_s0 = var_s2;
  do
  {
    *((s32 *) (D_0046FE54 + var_s0)) = 0;
    temp_v0 = FUN_00246ca0(var_s2, -1);
    temp_s1 = *((u8 **) (((s8 *) (temp_v0 + ((*((s32 *) (((s8 *) temp_v0) + 8))) * 4))) + 0x20));
    var_s2 = var_s2;
    if (strncmp_00127e88(temp_s1, &(*D_0046AE20), 4) == 0)
    {
      *((s32 *) (D_0046FE54 + var_s0)) = (int) (temp_s1 + (*((s32 *) (((s8 *) temp_s1) + 0xC))));
      *((s32 *) (((s8 *) (D_0046FE54 + var_s0)) + 8)) = (s32) (*((s32 *) (((s8 *) temp_s1) + 8)));
    }
    var_s2 += 1;
    var_s0 += 4;
  }
  while (var_s2 < 2);
}


