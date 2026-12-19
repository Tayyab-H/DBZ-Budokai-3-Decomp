#include "m2c_prelude.h"

extern s32 D_0046FD04;
extern s8 D_0047A5C0[];
extern s8 D_0047ACC0[];

void FUN_0012eba0(s32 arg0, s32 arg1, s8 *arg2)
{
  s8 *a3 = arg0 + (D_0047A5C0 + (arg1 << 6));
  s32 *a1 = (s32 *)((arg0 * 4) + (D_0047ACC0 + (arg1 << 8)));
  s32 g = D_0046FD04;
  s8 c;
  while ((c = *arg2++) != 0) {
    *a3++ = c;
    *a1++ = g;
  }
}
