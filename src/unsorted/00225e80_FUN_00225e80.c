#include "m2c_prelude.h"

s32 * FUN_0021c620();

void FUN_00225e80(void *arg0)
{
  s32 *temp_s0;
  s32 *temp_v0;
  s32 temp_a0;
  s8 *new_var;
  s32 temp_a0_2;
  temp_s0 = FUN_0021c620(*((s32 *) (((s8 *) arg0) + 0)));
  new_var = (s8 *) temp_s0;
  temp_v0 = FUN_0021c620(*((s32 *) (((s8 *) arg0) + 4)));
  *((s32 *) (((s8 *) temp_s0) + 0)) &= ~3;
  *((s32 *) (new_var + 0)) |= 2;
  *((s32 *) (((s8 *) temp_s0) + 0x14)) = (s32) (*((s32 *) (((s8 *) arg0) + 8)));
  temp_a0 = *((s32 *) (((s8 *) arg0) + 8));
  if ((*((s16 *) (((s8 *) temp_s0) + 0x50))) < temp_a0)
  {
    *((s16 *) (new_var + 0x50)) = (s16) temp_a0;
  }
  temp_a0_2 = *temp_v0;
  if (temp_a0_2 & 0xC)
  {
    *temp_v0 = temp_a0_2 & (~0xC);
    *temp_v0 |= 8;
  }
}


