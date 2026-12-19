#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cdbc0(void *arg0, s32 *arg1)
{
  s32 idx = **(s32 **)((s8 *)arg1 + 0x2C);
  void *p = ((void **)((s8 *)D_00470570 + 0x8934))[idx];
  *arg1 = (s32)*(float *)((s8 *)p + 0x17c0);
  return 1;
}
