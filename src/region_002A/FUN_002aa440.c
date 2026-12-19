#include "m2c_prelude.h"

extern M2C_UNK D_002AA400[];

s32 FUN_002aa440(u8 *arg0, u8 *arg1)
{
  f32 *p = *((f32 **) (arg1 + 0x2C));
  if ((s32) *p <= 0)
  {
    return 1;
  }
  *((M2C_UNK **) (arg0 + 0x10)) = &(*D_002AA400);
  return 3;
}
