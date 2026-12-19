#include "m2c_prelude.h"

u8 *FUN_00246ca0(s32, s32);
s32 strncmp_00127e88(void *, void *, s32);
extern char D_0046ADC8[];
extern s32 *D_0046FE50;

void FUN_00248cc0(void)
{
  s32 i;
  u8 *v;
  u8 *s;
  for (i = 0; i < 2; i++)
  {
    D_0046FE50[i] = 0;
    v = FUN_00246ca0(i, -1);
    s = *(u8 **)(v + *(s32 *)(v + 0xC) * 4 + 0x20);
    if (strncmp_00127e88(s, D_0046ADC8, 4) == 0)
    {
      D_0046FE50[i] = (s32)(s + *(s32 *)(s + 0xC));
      D_0046FE50[i + 2] = *(s32 *)(s + 8);
    }
  }
}
