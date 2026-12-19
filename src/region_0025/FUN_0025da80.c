#include "m2c_prelude.h"

M2C_UNK FUN_0020e070();

s32 FUN_0025da80(void *arg0, void *arg1)
{
  f32 sp28[3];
  FUN_0020e070(*(*((s32 **) (((s8 *) arg1) + 0x2C))), sp28);
  *((f32 *) (((s8 *) arg1) + 0x40)) = sp28[2];
  return 1;
}

