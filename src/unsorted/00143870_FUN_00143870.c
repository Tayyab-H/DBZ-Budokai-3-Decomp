#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();
s32 sceSifCallRpc();
s32 sceSifCheckStatRpc();
extern s32 D_00470320;
extern s32 D_00470324;
extern s32 D_00470328;
extern s32 D_0047032C;
extern s32 D_00470330;
extern s32 D_00470334;
extern s32 D_00470338;
extern volatile s32 D_0047E2C0[];
extern M2C_UNK D_0047E3C0[];
extern s32 D_0047E3F0[];
extern s32 D_0047E3F4[];
extern s32 D_0047E3F8[];
extern s32 D_0047E3FC[];

s32 FUN_00143870(u8 *arg0)
{
  if (D_00470328 != 0)
  {
    return -2;
  }
  do
  {
  }
  while (sceSifCheckStatRpc(&(*D_0047E3C0)) != 0);
  memcpy_00125740(D_00470320, arg0, 0x10);
  if (sceSifCallRpc(&(*D_0047E3C0), 4, 0, D_00470320, 0x10, D_0047E2C0, 0x10U, 0, 0) < 0)
  {
    return -1;
  }
  if ((*D_0047E2C0) == (-1))
  {
    return -2;
  }
  *((s32 *) (((s16 *) arg0) + 0x6)) = *D_0047E2C0;
  *D_0047E3F0 = *((s32 *) (((s8 *) arg0) + 0));
  *D_0047E3F4 = *((s32 *) (((s8 *) arg0) + 4));
  *D_0047E3F8 = *((s32 *) (((s8 *) arg0) + 8));
  *D_0047E3FC = *((s32 *) (((s8 *) arg0) + 0xC));
  D_00470328 = 1;
  D_0047032C = 0;
  D_00470334 = *((s32 *) (((s8 *) arg0) + 8));
  D_00470338 = *((s32 *) (((s8 *) arg0) + 0xC));
  D_00470330 = *((s32 *) (((s8 *) arg0) + 4));
  D_00470324 = 0;
  return 0;
}





