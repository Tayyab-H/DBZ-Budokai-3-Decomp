#include "m2c_prelude.h"

s32 FUN_001a2010(s32 arg0, s32 arg1, s32 arg2);
char *strcpy_00127a88(char *dst, const char *src);
extern s32 D_00470540;
extern s32 D_00470544;
extern void (*D_00470560)();
extern char D_00492D50[];
extern void FUN_001a2e40();

s32 FUN_001a21d0(s32 arg0, s32 arg1, const char *arg2, s32 arg3, s32 arg4)
{
  s32 result;
  result = FUN_001a2010(arg0, arg1, 1);
  if (result != 0)
  {
    return result;
  }
  strcpy_00127a88(D_00492D50, arg2);
  D_00470540 = arg3;
  D_00470544 = arg4;
  D_00470560 = FUN_001a2e40;
  return result;
}

