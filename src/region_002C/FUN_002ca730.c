#include "m2c_prelude.h"

extern void *D_0047091C;

s32 FUN_002ca730(void *arg0)
{
  s32 i;
  s16 *t;
  s16 **p;
  s16 n;
  s32 ret = -2;
  s8 *g = D_0047091C;

  if (*(s32 *)(g + 0x20) != 2)
    return ret;
  if (*(s32 *)(*(s8 **)g + 0x1350) == *(s8 *)((s8 *)arg0 + 6) && *(u8 *)((s8 *)arg0 + 7) <= 0)
  {
    n = *(s16 *)((s8 *)arg0 + 2);
    i = 0;
    if (i < n)
    {
    p = *(s16 ***)((s8 *)arg0 + 0xC);
    do
    {
      t = *p;
      if (t[0] == 2 && t[1] == 3)
      {
        *(s32 *)(g + 0x20) += 1;
        ret = i;
        break;
      }
      i++, p++;
    } while (i < n);
    }
  }
  return ret;
}
