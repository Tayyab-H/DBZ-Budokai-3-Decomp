#include "m2c_prelude.h"

s32 FUN_002537e0(s32 a, s32 b);
extern s32 D_005C9F10[];

void FUN_002e9b10(s16 *arg0, s16 *arg1)
{
  s32 i;
  s32 r;
  for (i = 0; i < 16; i++)
  {
    r = FUN_002537e0(arg0[i], arg1[i]);
    D_005C9F10[i + 4] = r;
    if (r == -1)
      break;
  }
}
