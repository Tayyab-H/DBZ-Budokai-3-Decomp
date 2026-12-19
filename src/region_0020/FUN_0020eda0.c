#include "m2c_prelude.h"

M2C_UNK FUN_0020ba60();
M2C_UNK FUN_0020bdb0();
extern void *D_00470570;
extern s8 D_00568C90[];

void FUN_0020eda0(s32 arg0)
{
  void *temp_a0;
  if ((*((s8 *) (((s8 *) D_00470570) + 0x8975))) != 1)
  {
    temp_a0 = D_00568C90 + (arg0 * 0x2140);
    if ((*((s32 *) (((s8 *) temp_a0) + 0x94))) != 0)
    {
      FUN_0020bdb0(temp_a0, arg0 * 0x84);
      FUN_0020ba60();
    }
  }
}

