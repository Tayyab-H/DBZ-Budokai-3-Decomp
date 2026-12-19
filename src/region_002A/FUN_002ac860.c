#include "m2c_prelude.h"

typedef struct { u8 pad[8]; u8 *p; u8 pad2[0x30-12]; } E;
typedef struct { E e[3]; } G;
extern G D_005BC440[];

s32 FUN_002ac860(s32 **arg0, u8 *arg1)
{
  u8 *a3 = *(u8 **)(arg1 + 0x2C);
  u16 mask = ~*(u16 *)a3;
  s32 i = *(s32 *)(a3 + 4) + 1;
  u8 *p = *(u8 **)((u8 *)D_005BC440[**arg0].e + i * 0x30 + 8);
  *(u16 *)(p + 0x32) &= mask;
  return 1;
}
