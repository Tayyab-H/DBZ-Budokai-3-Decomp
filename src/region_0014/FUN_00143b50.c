#include "m2c_prelude.h"

s32 sceSifCallRpc();
s32 sceSifCheckStatRpc();
extern u8 *D_00470320;
extern M2C_UNK D_0047E3C0[];

s32 FUN_00143b50(s32 arg0, s32 arg1)
{
  u8 *temp_s0;
  temp_s0 = D_00470320;
  if (arg1 == arg0)
  {
    return 0;
  }
  do
  {
  }
  while (sceSifCheckStatRpc(&(*D_0047E3C0)) != 0);
  *((s32 *) (((s8 *) temp_s0) + 0)) = arg1;
  *((s32 *) (((s8 *) temp_s0) + 4)) = arg0;
  return -(sceSifCallRpc(&(*D_0047E3C0), 0x1B, 3, D_00470320, 0x10, 0, 0, 0, 0) < 0);
}

