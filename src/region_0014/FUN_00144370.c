#include "m2c_prelude.h"

s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);
s32 sceSifCheckStatRpc(void *);
extern u8 *D_00470320;
extern M2C_UNK D_0047E3C0[];

s32 FUN_00144370(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 *p;
  while (sceSifCheckStatRpc(D_0047E3C0) != 0);
  p = (s32 *) D_00470320;
  p[0] = arg0;
  p[1] = arg1;
  p[2] = arg2;
  p[3] = arg3;
  p[4] = 0;
  return -(sceSifCallRpc(D_0047E3C0, 0xF, 3, D_00470320, 0x20, 0, 0, 0, 0) < 0);
}
