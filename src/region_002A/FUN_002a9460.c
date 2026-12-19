#include "m2c_prelude.h"

extern M2C_UNK D_005AB3A0[];

void FUN_002a9460(s32 arg0, s32 arg1)
{
  M2C_UNK *new_var;
  {
    u8 *vu_ptr0 = (u8 *) (&(*(new_var = D_005AB3A0)));
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(vu_ptr0)
}
  }
  *((s32 *) (((s8 *) (&(*new_var))) + 0x10)) = arg1;
}

