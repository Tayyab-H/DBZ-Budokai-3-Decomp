#include "m2c_prelude.h"

s64 FUN_0027dab0();
M2C_UNK FUN_0027e120();
M2C_UNK FUN_0027ea60();
u8 *FUN_00287e60(u8, u8);
extern f32 D_004703BC;
extern u8 D_004B4B56[];
extern void FUN_0027fae0();

void FUN_0027fca0(u8 *arg0)
{
  M2C_UNK *var_v1;
  u8 *s2;
  u8 *s1;
  u8 var_s0;
  f32 temp_f1;

  s2 = arg0 + 0x30;
  s1 = *((u8 **) (arg0 + 0x38));
  FUN_0027ea60(s1);
  temp_f1 = *((f32 *) (s1 + 0x40));
  if (!(temp_f1 <= 0.0f))
  {
    *((f32 *) (s1 + 0x40)) = temp_f1 - D_004703BC;
    return;
  }
  if (((((s64) (FUN_0027dab0(*((s32 *) (s1 + 0))) << 0x38)) >> 0x38) == 7) && ((((s64) (FUN_0027dab0(*((s32 *) (s1 + 4))) << 0x38)) >> 0x38) == 7))
  {
    if (*((s32 *) (s1 + 0)) != 0)
    {
      FUN_0027e120(*((s32 *) (s1 + 0)));
      *((s32 *) (s1 + 0)) = 0;
    }
    if (*((s32 *) (s1 + 4)) != 0)
    {
      FUN_0027e120(*((s32 *) (s1 + 4)));
      *((s32 *) (s1 + 4)) = 0;
    }
    switch (*((s8 *) (s2 + 5)))
    {
      case 0:
        var_s0 = 2;
        break;
      case 1:
        var_s0 = 6;
        break;
      case 2:
        var_s0 = 4;
        break;
      case 3:
        var_s0 = 6;
        break;
    }

    *((u8 **) (s1 + 8)) = FUN_00287e60(var_s0, *D_004B4B56);
    *((s8 *) (s1 + 0x3D)) = 6;
    var_v1 = &FUN_0027fae0;
    if ((&FUN_0027fae0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (arg0 + 0x1C)) = var_v1;
  }
}
