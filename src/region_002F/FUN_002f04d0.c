#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
void FUN_00143f20(s32 a0, s32 a1, f32 f);
M2C_UNK FUN_002ee360();
extern f32 D_004E0614[];
extern void FUN_002ef390();

void FUN_002f04d0(u8 *arg0)
{
  u8 *s0 = *((u8 **) (arg0 + 0x30));
  FUN_00143f20(0, 0, D_004E0614[0]);
  if (!(D_004E0614[0] <= 0.0f))
  {
    FUN_00143d60(0, 0, 0x16, 0);
  }
  FUN_002ee360(s0);
  *((s32 *) (s0 + 0x1C)) = 0x42700000;
  *((s16 *) (s0 + 0)) = 5;
  *((s16 *) (s0 + 4)) = 5;
  *((void **) (arg0 + 0x1C)) = (FUN_002ef390 == 0) ? 0 : (void *) FUN_002ef390;
}

