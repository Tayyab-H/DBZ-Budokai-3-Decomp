#include "m2c_prelude.h"

s32 FUN_001a2010();
M2C_UNK FUN_00288870();
extern M2C_UNK D_0028DDF0[];
extern s32 D_0047084C;
extern void (*D_00470894)();
extern void FUN_00289210();

void FUN_00289380(u8 *arg0)
{
  M2C_UNK *var_v1;
  if (FUN_001a2010(D_0047084C, 0, 0) == 0)
  {
    FUN_00288870(0x20);
    var_v1 = &(*D_0028DDF0);
    *((M2C_UNK **)(arg0 + 0x1c)) = var_v1 == 0 ? 0 : var_v1;
    D_00470894 = &FUN_00289210;
  }
}

