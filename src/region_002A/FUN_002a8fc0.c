#include "m2c_prelude.h"

M2C_UNK FUN_002a11e0();
M2C_UNK FUN_002a92b0();
M2C_UNK memset_001258f8();
extern s32 D_004700A0;
extern s32 D_004700A4;
extern s32 D_004700A8;
extern s32 D_004700AC;
extern s32 D_004708D0;
extern s8 D_004708D4;
extern s32 D_004708D8;
extern M2C_UNK D_005AB8D0[];
extern s8 D_005ABA60[];

void FUN_002a8fc0(void)
{
  s8 *var_s2;
  s32 var_s0_2;
  s8 *var_s1;
  D_004708D0 = 0;
  var_s0_2 = 0;
  do
  {
    FUN_002a92b0(var_s0_2);
    var_s0_2 += 1;
  }
  while (var_s0_2 < 2);
  FUN_002a11e0();
  D_004708D4 = 0;
  D_004700A0 = -1;
  var_s0_2 = 0;
  D_004700A4 = -1;
  var_s2 = &(*D_005AB8D0);
  D_004700A8 = -1;
  var_s1 = &(*D_005ABA60);
  D_004700AC = -1;
  D_004708D8 = 0;
  do
  {
    memset_001258f8(var_s2, 0, 0x10);
    var_s0_2 += 1;
    *var_s1 = 0;
    var_s2 += 0x10;
    var_s1 += 1;
  }
  while (var_s0_2 < 0x19);
}

