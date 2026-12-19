#include "m2c_prelude.h"

s32 FUN_002ca7d0();
extern s64 D_00470138;
extern u8 *D_0047091C;

s32 FUN_002cae50(void)
{
  unsigned long long sp28;
  s64 *a1;
  s32 *s0;
  u8 *v1;
  u8 *a0;
  s32 v0;
  a1 = &sp28;
  *a1 = D_00470138;
  s0 = (s32 *) (D_0047091C + 0x20);
  v1 = *((u8 **) D_0047091C);
  a0 = v1 + 0x1360;
  if (v1[0xCB2] == 1)
  {
    v0 = FUN_002ca7d0(a0, a1);
    if (s0[0] < v0)
    {
      s0[0] = v0;
      s0[1] = s0[1] + 1;
    }
  }
  return s0[1] >= 3;
}

