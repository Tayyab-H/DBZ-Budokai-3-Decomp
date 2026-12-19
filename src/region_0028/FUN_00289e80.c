#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
M2C_UNK FUN_00143f20(M2C_UNK a, float b, M2C_UNK c);
M2C_UNK FUN_00288870();
extern M2C_UNK D_0028DDA0[];
extern M2C_UNK D_0028DDB0[];
extern s32 D_00470858;
extern u8 *D_0047088C;
extern M2C_UNK *D_00470894;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern f32 D_004E0614[];

void FUN_00289e80(void)
{
  s8 *new_var;
  M2C_UNK *var_v1;
  if (((*D_00492FCE) | (*D_00493086)) & 0x4000)
  {
    FUN_00143f20(0, *D_004E0614, 0);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 3, 0);
    }
    D_00470858 = 2;
    FUN_00288870(-1);
    var_v1 = &(*D_0028DDB0);
    new_var = (s8 *) D_0047088C;
    *((M2C_UNK **) (new_var + 0x1C)) = var_v1 == 0 ? 0 : var_v1;
    D_00470894 = &(*D_0028DDA0);
  }
}


