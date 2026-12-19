#include "m2c_prelude.h"

extern s32 D_0047022C;

s32 allocate_16byte_aligned_block_from_end(s32 arg0)
{
  arg0 = ((s32) (arg0 + 0xF)) >> 4;
  D_0047022C -= arg0 * 0x10;
  return D_0047022C;
}

