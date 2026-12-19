#include "m2c_prelude.h"

extern u8 D_004508F0[];

void *FUN_00240ef0(s32 arg0)
{
  return D_004508F0 + arg0 * 0x38;
}

