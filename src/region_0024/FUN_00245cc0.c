#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern s32 D_00451B10[];
extern s32 D_0046FE4C;

void FUN_00245cc0(u8 *arg0, s32 arg1)
{
  s32 temp_a0;
  s32 temp_a3;
  u8 *temp_s0;
  temp_a3 = *((s32 *) (((s8 *) arg0) + 0x1350));
  temp_a0 = D_00451B10[arg1];
  temp_s0 = (u8 *) (D_0046FE4C + (temp_a3 * 0x480) + 0x270);
  if (temp_a0 != (-1))
  {
    *((s32 *) (((s8 *) temp_s0) + 0)) = queue_file_read_by_id(temp_a0, 0, 1, temp_a3);
    *((s32 *) (((s8 *) temp_s0) + 0x14)) = 0;
  }
}

