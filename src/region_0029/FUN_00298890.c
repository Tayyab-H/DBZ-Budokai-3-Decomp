#include "m2c_prelude.h"

s32 FUN_002908d0();
extern s32 D_005AA604[];

void FUN_00298890(s32 arg0, s32 arg1)
{
  u32 temp_v0;
  s32 new_var;
  temp_v0 = FUN_002908d0(arg0);
  if (temp_v0 != (-1))
  {
    *((s32 *) (((s8 *) ((temp_v0 * 4) + ((0, new_var = *D_005AA604)))) + 0x11A0)) = arg1;
  }
}


