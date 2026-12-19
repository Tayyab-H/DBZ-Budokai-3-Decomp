#include "m2c_prelude.h"

M2C_UNK FUN_00208f70();
M2C_UNK FUN_00240a90();
extern M2C_UNK D_004505F0[];
extern s32 D_0046FE44;

void FUN_00240c30(s32 arg0)
{
  f32 temp_f1;
  unsigned int temp_a3;
  u8 *temp_a1;
  u8 *temp_a2;
  FUN_00240a90();
  temp_a3 = arg0 << 7;
  temp_a2 = (unsigned char *) (D_0046FE44 + temp_a3);
  temp_a1 = &(*D_004505F0);
  temp_a1 = (0, temp_a1 + (arg0 * 0xC0));
  if ((*((s8 *) (((s8 *) temp_a2) + 0x3D))) != (-1))
  {
    temp_f1 = *((f32 *) (((s8 *) temp_a2) + 0x24));
    if (!(temp_f1 < 0.0f))
    {
      *((f32 *) (((s8 *) temp_a1) + 0x60)) = (f32) (0.2f * temp_f1);
    }
    else
    {
      *((f32 *) (((s8 *) temp_a1) + 0x60)) = 0.0f;
    }
    FUN_00208f70(*((s32 *) (((s8 *) temp_a2) + 0x48)), temp_a1, temp_a2, temp_a3);
  }
}


