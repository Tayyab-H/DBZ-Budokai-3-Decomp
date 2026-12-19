#include "m2c_prelude.h"

extern u8 D_00568C90[];

void FUN_0020f4a0(s32 arg0, f32 fparg0, f32 fparg1)
{
  void *temp_v1;
  temp_v1 = D_00568C90 + ((arg0 * 133) << 6);
  *((f32 *) (((s8 *) temp_v1) + 0x2118)) = fparg0;
  *((f32 *) (((s8 *) temp_v1) + 0x211C)) = fparg1;
}

