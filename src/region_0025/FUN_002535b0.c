#include "m2c_prelude.h"

M2C_UNK memcpy_00125740(void *dst, void *src, s32 n);
extern M2C_UNK D_00452900[];

void FUN_002535b0(s32 arg0, s32 arg1)
{
  memcpy_00125740((void *)arg1, (s8 *)D_00452900 + (arg0 * 0x10), 0x10);
}

