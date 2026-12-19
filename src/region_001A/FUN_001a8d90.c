#include "m2c_prelude.h"
s32 FUN_001a8d90(void *arg0, void *arg1)
{
  u16 first;
  u16 second;
  u16 low2;
  unsigned int low1;
  u16 high2;
  u32 high1;
  s8 flag;
  int i;
  first = *((u16 *) (((s8 *) arg0) + 12));
  flag = *((s8 *) (((s8 *) arg1) + 0x1FFD));
  second = *((u16 *) (((s8 *) arg1) + 0xCB2));
  high2 = second & 0xFF00;
  low1 = first & 0xFF;
  high1 = first & 0xFF00;
  low2 = second & 0xFF;
  if (flag)
  {
    high2 &= 0xBFFF;
  }
  if (high2 & 0x4000)
  {
    if (!(high1 & 0x4000))
    {
      return 0;
    }
  }
  else
  {
    if (high1)
    {
      if (!high2)
      {
        return 0;
      }
      high2 >>= 8;
      high1 >>= 8;
      for (i = 0; i < 8; i++)
      {
        if ((high1 & 1) && (!(high2 & 1)))
        {
          return 0;
        }
        high2 >>= 1;
        high1 >>= 1;
      }

    }
  }
  return (low2 & low1) != 0;
}

