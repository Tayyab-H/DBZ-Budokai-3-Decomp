#include "m2c_prelude.h"

s32 sceSifCallRpc();
s32 sceSifCheckStatRpc();
extern u8 *D_00470320;
extern M2C_UNK D_0047E3C0[];

s32 FUN_00144c00(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
  s32 *p;
  do
  {
  }
  while (sceSifCheckStatRpc(&(*D_0047E3C0)) != 0);
  p = (s32 *) D_00470320;
  p[0] = arg0;
  p[1] = arg1;
  *((s16 *) (p + 2)) = arg2;
  *((s16 *) (p + 2) + 1) = arg3;
  p[3] = arg4;
  p[4] = arg5;
  *((s16 *) (p + 5)) = arg2;
  *((s16 *) (p + 5) + 1) = arg3;
  return -(sceSifCallRpc(&(*D_0047E3C0), 0x22, 3, D_00470320, 0x18, 0, 0, 0, 0) < 0);
}
