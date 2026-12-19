#include "m2c_prelude.h"

typedef struct { u8 pad[8]; u8 *p; u8 pad2[0x24]; } E30;
typedef struct { E30 e[3]; } E90;
extern E90 D_005BC440[];

s32 FUN_002ac8c0(s32 **arg0, u8 *arg1)
{
  u16 *p = *(u16 **)(arg1 + 0x2C);
  u16 f = p[0];
  E90 *b = &D_005BC440[**arg0];
  s32 n = ((s32 *)p)[1] + 1;
  u8 *t = *(u8 **)((u8 *)b + n * 0x30 + 8);
  if (f & 0x30)
    *(u16 *)(t + 0x32) &= 0xFFCF;
  *(u16 *)(t + 0x32) |= f;
  return 1;
}
