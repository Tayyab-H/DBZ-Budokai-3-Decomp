#include "m2c_prelude.h"

M2C_UNK FUN_0020e070();

s32 FUN_0025dac0(void *arg0, void *arg1)
{
  f32 sp20[4];
  FUN_0020e070(*(*((s32 **) (((s8 *) arg1) + 0x2C))), sp20);
  *((f32 *) (((s8 *) arg1) + 0x40)) = sp20[1];
  return 1;
}

