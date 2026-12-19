#include "m2c_prelude.h"

extern u8 *D_004708CC;

void FUN_002a0c60(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 temp_v1;
  int new_var;
  new_var = 0x50;
  temp_v1 = (((*((s32 *) ((*((s32 *) (((s8 *) D_004708CC) + 0x44))) + (arg0 * 4)))) + (arg1 * 0xE0)) + (arg2 * new_var)) + 0x40;
  /* VU0 macro code */
asm {
lqc2 vf1, 0(arg3)
sqc2 vf1, 0(temp_v1)
}
}

