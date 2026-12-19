#include "m2c_prelude.h"

extern u8 D_00568C90[];

void FUN_0020f1d0(s32 arg0, f32 fparg0)
{
  u8 *temp_v1;
  temp_v1 = D_00568C90 + (arg0 * 0x2140);
  *((f32 *) (temp_v1 + 0x2104)) = fparg0 - (*((f32 *) (temp_v1 + 0x2110)));
}

