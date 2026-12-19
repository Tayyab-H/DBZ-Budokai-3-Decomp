#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();
s32 sceSifCallRpc();
s32 sceSifCheckStatRpc();
extern s32 D_00470320;
extern M2C_UNK D_0047E3C0[];

s32 call_sif_rpc_operation_0x13(s32 arg0)
{
  s32 sp2C;
  sp2C = arg0;
  do
  {
  }
  while (sceSifCheckStatRpc(&(*D_0047E3C0)) != 0);
  memcpy_00125740(D_00470320, &sp2C, 4);
  return -(sceSifCallRpc(&(*D_0047E3C0), 0x13, 3, D_00470320, 4, 0, 0, 0, 0) < 0);
}

