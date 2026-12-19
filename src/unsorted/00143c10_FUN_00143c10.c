#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();
s32 sceSifCallRpc(void *, s32, s32, s32, s32, volatile s32 *, s32, void *, void *);
s32 sceSifCheckStatRpc();
extern s32 D_00470320;
extern volatile u32 D_00470324;
extern volatile s32 D_00470328;
extern s32 D_0047032C;
extern s32 D_00470330;
extern s32 D_00470334;
extern s32 D_00470338;
extern volatile s32 D_0047E2C0[];
extern M2C_UNK D_0047E3C0[];
extern s32 D_0047E400[];
extern s32 D_0047E404[];
extern s32 D_0047E408[];
extern s32 D_0047E40C[];

s32 FUN_00143c10(s32 *arg0)
{
  if (D_00470328 != 0)
  {
    return -2;
  }
  do
  {
  }
  while (sceSifCheckStatRpc(D_0047E3C0) != 0);
  memcpy_00125740(D_00470320, arg0, 0x10);
  if (sceSifCallRpc(D_0047E3C0, 0x11, 0, D_00470320, 0x10, D_0047E2C0, 0x10, 0, 0) < 0)
  {
    return -1;
  }
  if ((*D_0047E2C0) == (-1))
  {
    return -2;
  }
  arg0[3] = *D_0047E2C0;
  *D_0047E400 = arg0[0];
  *D_0047E404 = arg0[1];
  *D_0047E408 = arg0[2];
  *D_0047E40C = arg0[3];
  {
    s32 active = 1;
    D_00470328 = active;
    D_0047032C = 0;
    D_00470334 = arg0[2];
    D_00470338 = arg0[3];
    D_00470330 = arg0[1];
  }
  D_00470324 = 1;
  return 0;
}


