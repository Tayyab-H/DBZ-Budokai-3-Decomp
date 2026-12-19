#include "m2c_prelude.h"

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 sceSifCheckStatRpc(void *);
extern s32 *D_00470320;
extern u8 D_0047E3C0[];

s32 FUN_00143e70(s32 arg0, s32 arg1, s32 arg2)
{
  while (sceSifCheckStatRpc(D_0047E3C0) != 0)
  {
  }
  {
    s32 *p = D_00470320;
    p[0] = arg0;
    p[1] = arg1;
    p[2] = arg2;
  }
  return -(sceSifCallRpc(D_0047E3C0, 8, 3, D_00470320, 0x10, 0, 0, 0, 0) < 0);
}
