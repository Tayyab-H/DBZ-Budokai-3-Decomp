#include "m2c_prelude.h"

extern u8 D_00568C90[];

void FUN_0020f410(s32 arg0, f32 fparg0)
{
  *((f32 *) (D_00568C90 + (arg0 * 0x2140) + 0x212C)) = fparg0;
}

