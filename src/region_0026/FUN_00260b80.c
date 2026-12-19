#include "m2c_prelude.h"

extern s32 D_0058EE90[];
extern s32 D_0058EED0[];
extern s32 D_0058EF10[];

void FUN_00260b80(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  if (arg0 != 0)
  {
    D_0058EE90[arg3] = arg0;
  }
  if (arg1 != 0)
  {
    D_0058EED0[arg3] = arg1;
  }
  if (arg2 != 0)
  {
    D_0058EF10[arg3] = arg2;
  }
}


