#include "m2c_prelude.h"

extern M2C_UNK D_004708F0;

s32 FUN_002aa520(s32 **arg0, s32 *arg1)
{
  f32 tmp = ((f32 *)&D_004708F0)[*(*arg0)];
  *arg1 = (s32)(0.5f + tmp);
  return 1;
}
