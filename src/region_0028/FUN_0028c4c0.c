#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
void FUN_00143f20(s32 arg0, s32 arg1, f32 arg2);
M2C_UNK FUN_00288870();
extern M2C_UNK D_0028DDA0[];
extern M2C_UNK D_0028DDB0[];
extern s32 D_00470850;
extern M2C_UNK *D_00470894;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern f32 D_004E0614[];

void FUN_0028c4c0(u8 *arg0)
{
  s32 temp_v1;
  temp_v1 = D_00470850 - 1;
  D_00470850 = temp_v1;
  if ((temp_v1 == 0) || (((*D_00492FCE) | (*D_00493086)) & 0x4000))
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 3, 0);
    }
    FUN_00288870(-1);
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = D_0028DDB0 == 0 ? 0 : D_0028DDB0;
    D_00470894 = D_0028DDA0;
  }
}

