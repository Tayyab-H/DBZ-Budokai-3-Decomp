#include "m2c_prelude.h"

s32 sceSifCallRpc(void *, s32, s32, void *, s32, s32, s32, s32, s32);
s32 sceSifCheckStatRpc(void *);
extern u8 *D_00470320;
extern M2C_UNK D_0047E3C0[];

volatile long FUN_00144050(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 fparg0, f32 fparg1, f32 fparg2)
{
  u8 *dst;
  f32 f;
  s64 local;
  do
  {
  }
  while (sceSifCheckStatRpc(&(*D_0047E3C0)) != 0);
  dst = (u8 *) D_00470320;
  *(s32 *) (dst + 0) = arg0;
  *((s32 *) (dst + 4)) = arg1;
  *((s32 *) (dst + 8)) = arg2;
  *((s32 *) (dst + 0xC)) = arg3;
  *((s32 *) (dst + 0x10)) = (s32) (127.0f * fparg0);
  *((s32 *) (dst + 0x14)) = (s32) (63.0f * fparg1) + 0x40;
  f = 0.0f;
  if (fparg2 <= 0.0f)
  {
    *(s32 *) (dst + 0x18) = -1;
  }
  else
  {
    f = (4096.0f * fparg2) / 48000.0f;
    *(s32 *) (dst + 0x18) = (s32) f;
  }
  local = 0;
  if (sceSifCallRpc(&(*D_0047E3C0), 0xF, 3, D_00470320, 0x20, 0, 0, 0, 0) < 0)
  {
    return -1;
  }
  return 0;
}
