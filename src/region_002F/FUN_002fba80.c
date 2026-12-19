#include "m2c_prelude.h"

M2C_UNK FUN_001f0810();
s32 FUN_002e3ed0();
M2C_UNK FUN_002e3ef0();
extern void *D_00470974;

void FUN_002fba80(void *arg0)
{
  *((s32 *) (((s8 *) D_00470974) + 0x294)) = (s32) ((*((s32 *) (((s8 *) D_00470974) + 0x294))) + 1);
  if (FUN_002e3ed0() > (3 - 1))
  {
    FUN_002e3ef0();
    FUN_001f0810(-1, 0);
    *((s32 *) (((s8 *) arg0) + 0x1C)) = 0;
  }
}

