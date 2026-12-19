#include "m2c_prelude.h"

extern u8 D_00568C90[];

void FUN_0020f470(s32 arg0, f32 fparg0, f32 fparg1, f32 fparg2)
{
  void *temp_v1;
  temp_v1 = D_00568C90 + (arg0 * 0x2140);
  *((f32 *) (((s8 *) temp_v1) + 0x30)) = fparg0;
  *((f32 *) (((s8 *) temp_v1) + 0x34)) = fparg1;
  *((f32 *) (((s8 *) temp_v1) + 0x38)) = fparg2;
}

