#include "m2c_prelude.h"

extern u8 *D_0046FDFC;

void FUN_0021c560(s32 arg0, f32 fparg0, f32 fparg1, f32 fparg2)
{
  u8 *p = D_0046FDFC;
  *(s32 *)(p + 0xDFC) = arg0;
  *(s32 *)(p + 0xE00) = 0;
  *(f32 *)(p + 0xE0C) = fparg1 - fparg0;
  *(f32 *)(p + 0xE04) = fparg0;
  *(f32 *)(p + 0xE08) = fparg1;
  *(f32 *)(p + 0xE10) = fparg2;
  if (arg0 == 0 || arg0 == 3)
    *(s32 *)(p + 0xDF8) = 3;
  else
    *(s32 *)(p + 0xDF8) = 2;
}
