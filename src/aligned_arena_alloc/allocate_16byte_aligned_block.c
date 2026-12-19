#include "m2c_prelude.h"

extern volatile s32 D_00470228;

s32 allocate_16byte_aligned_block(s32 arg0)
{
  s32 temp_v0;
  temp_v0 = D_00470228;
  D_00470228 += (arg0 + 0xF) & (~0xF);
  return temp_v0;
}


