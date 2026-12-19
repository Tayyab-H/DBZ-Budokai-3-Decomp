#include "m2c_prelude.h"

extern u8 D_004E0660[];

s32 FUN_002b1590(u8 *arg0)
{
  s32 count = *((s32 *) (arg0 + 0xB8));
  s32 *p = (s32 *) (arg0 + 0xB8);
  s32 total;
  s32 i;
  if ((*((s32 *) (arg0 + 0xB8))) == 0)
  {
    return 0;
  }
  total = 0;
  for (i = 0; i < (*((s32 *) (arg0 + 0xB8))); i++, p++)
  {
    total += D_004E0660[(p[1] * 40) + 8] & 7;
    if (total == (*((s32 *) (arg0 + 0x20))))
    {
      break;
    }
  }

  if (total < 7)
  {
    if (i >= ((*((s32 *) (arg0 + 0xB8))) - 1))
    {
      *((s32 *) (arg0 + 0x20)) = total + 1;
    }
    else
    {
      s32 *q = (s32 *) (arg0 + 0xB8);
      s32 sum = 0;
      s32 j;
      s32 n = *((volatile s32 *) (arg0 + 0xB8));
      for (j = 0; j < n; j++, q++)
      {
        if (j > (i + 1))
        {
          break;
        }
        sum += D_004E0660[(q[1] * 40) + 8] & 7;
      }

      *((s32 *) (arg0 + 0x20)) = sum;
    }
    return 1;
  }
  return 0;
}


