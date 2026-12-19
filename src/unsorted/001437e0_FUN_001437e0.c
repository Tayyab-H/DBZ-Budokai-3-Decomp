#include "m2c_prelude.h"

void memcpy_00125740(void *, s32, s32);
s32 sceSifCallRpc();
s32 sceSifCheckStatRpc(void *);
extern void *D_00470320;
extern M2C_UNK D_0047E3C0[];

s32 FUN_001437e0(s32 arg0)
{
  while (sceSifCheckStatRpc(D_0047E3C0) != 0)
  {
  }
  memcpy_00125740(D_00470320, arg0, 0x40);
  return -(sceSifCallRpc(D_0047E3C0, 3, 3, D_00470320, 0x40, 0, 0, 0, 0) < 0);
}
