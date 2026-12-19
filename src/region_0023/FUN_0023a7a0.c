#include "m2c_prelude.h"

void retire_tcb_record(s32);
extern s32 D_0047072C;
extern s32 D_0058BEB0[30];
extern s32 D_0058BF24[6];

void FUN_0023a7a0(void)
{
  s32 i;
  s32 *p;
  if (D_0047072C != 0)
  {
    i = 0;
    p = D_0058BEB0;
    do
    {
      if ((*p) != 0)
      {
        retire_tcb_record(*p);
        *p = 0;
      }
      i++;
      p++;
    }
    while (i < 30);
  }
  D_0047072C = 1;
  i = 29;
  p = D_0058BF24;
  do
  {
    *p = 0;
    *(p - 1) = 0;
    *(p - 2) = 0;
    *(p - 3) = 0;
    *(p - 4) = 0;
    *(p - 5) = 0;
    p -= 6;
    i -= 6;
  }
  while (i >= 0);
}



