#include "m2c_prelude.h"

extern M2C_UNK *D_004702E0;
extern s32 D_004702E4;
extern M2C_UNK D_0047D800[];

s32 discard_vu_matrix_states(s32 arg0)
{
  u8 *tmp;
  D_004702E4 -= arg0;
  if (D_004702E4 < 0)
  {
    D_004702E4 = 0;
    D_004702E0 = &(*D_0047D800);
    return 0;
  }
  tmp = D_004702E0;
  D_004702E0 = (tmp -= arg0 << 6);
  return -1;
}

