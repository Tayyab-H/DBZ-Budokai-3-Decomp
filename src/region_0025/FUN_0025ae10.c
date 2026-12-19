#include "m2c_prelude.h"

void memcpy_00125740(void *, void *, s32);
extern u8 *D_0058D4E8[];

s32 FUN_0025ae10(void *arg0, u8 *arg1)
{
  s32 buf[5];
  u8 *p;
  s32 *src = *(s32 **)(arg1 + 0x2C);
  s32 *d;
  buf[0] = src[4];
  buf[1] = src[3];
  buf[2] = src[2];
  buf[3] = src[1];
  buf[4] = src[0];
  if ((p = D_0058D4E8[0]) != 0) {
    d = (s32 *)(p + 0x30);
    memcpy_00125740((u8 *)d + 0x14, buf, 0x14);
    d[5] &= 0xF;
    d[6] &= 0xF;
    d[7] &= 0xF;
    d[8] &= 0xF;
    d[9] &= 0xF;
  }
  return 1;
}
