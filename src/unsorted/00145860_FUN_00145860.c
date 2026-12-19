#include "m2c_prelude.h"

void prepare_dual_context_records(u32);
extern volatile u32 D_0046FD4C;
extern volatile u32 D_0046FD54;
extern volatile s32 D_0046FD58;
extern volatile u32 D_0046FD5C;
extern volatile u32 D_0046FD60;
extern volatile u32 D_0046FD64;
extern volatile s32 D_0046FD68;
extern volatile s32 D_0046FD6C;
extern s32 D_0047038C;

void FUN_00145860(s32 context_selector, u32 start, s32 length)
{
  u32 available;
  int automatic_length;
  u32 limit;
  if (context_selector == 0)
  {
    const u32 automatic_start = (u32)-1;
    if (start == automatic_start)
    {
      D_0046FD5C = D_0046FD64;
    }
    else
    {
      D_0046FD5C = start;
    }
    automatic_length = -1;
    if (length == automatic_length)
    {
      D_0046FD54 = D_0046FD4C;
    }
    else
    {
      D_0046FD54 = length;
    }
  }
  else
  {
    
    if (start == (u32)-1)
    {
      D_0046FD60 = D_0046FD5C + D_0046FD54;
    }
    else
    {
      D_0046FD60 = start;
    }
    if (length == (-1))
    {
      start = D_0046FD60;
      available = 0x3FC0;
      available -= D_0046FD6C;
      limit = available - D_0046FD68;
      if (start < ((u32) limit))
      {
        available = 0x3FC0;
        available -= D_0046FD6C;
        available -= D_0046FD68;
        D_0046FD58 = available - D_0046FD60;
        D_0047038C = -1;
      }
      else
      {
        available = 0x3FC0;
        available -= D_0046FD6C;
        available -= D_0046FD68;
        D_0046FD54 = available - D_0046FD5C;
        D_0046FD58 = 0;
        D_0046FD60 = D_0046FD5C;
        D_0047038C = 0;
      }
    }
    else
    {
      D_0046FD58 = length;
    }
  }
  prepare_dual_context_records((u32)context_selector);
}



