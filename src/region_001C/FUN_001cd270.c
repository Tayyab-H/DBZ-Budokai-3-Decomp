#include "m2c_prelude.h"

void FUN_001a8770(s32, void *);
void memset_001258f8(void *, s32, s32);

typedef struct {
  s32 pad[8];
  s32 a20;
  s32 a24;
  s32 pad2[2];
  s32 a30;
  s32 pad3[7];
} Buf;

s32 FUN_001cd270(void *arg0, void *arg1)
{
  Buf b;
  s32 v = **(s32 **)((u8 *)arg1 + 0x2C);
  memset_001258f8(&b, 0, 0x50);
  b.a30 = v;
  b.a20 = 0;
  b.a24 = 0;
  FUN_001a8770(1, &b);
  return 1;
}
