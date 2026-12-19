#include "m2c_prelude.h"

extern u8 *D_004708CC;

void FUN_002a0b70(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 temp_v1;
  s32 *new_var;
  new_var = &(*((s32 *) ((*((s32 *) (((s8 *) D_004708CC) + 0x44))) + (arg0 * 4))));
  temp_v1 = (((*new_var) + (arg1 * 0xE0)) + (arg2 * 0x50)) + 0x70;
  /* VU0 macro code */
asm {
lqc2 vf1, 0(arg3)
sqc2 vf1, 0(temp_v1)
}
}

