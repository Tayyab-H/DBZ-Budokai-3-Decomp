#include "m2c_prelude.h"

s32 FUN_00143870();
extern u8 D_005BC560[];

s32 FUN_002abfc0(u8 *arg0, u8 *arg1)
{
  volatile unsigned int new_var[3];
  s32 temp_a1;
  s32 temp_a1_2;
  s32 temp_a2;
  u8 *temp_v1;
  temp_a1 = *(*((s32 **) (((s8 *) arg1) + 0x2C)));
  temp_a2 = *(*((s32 **) (((s8 *) arg0) + 0)));
  new_var[0] = temp_a1;
  temp_a1_2 = temp_a2 * 0x240;
  temp_v1 = ((&(*D_005BC560)) + temp_a1_2) + (temp_a1 * 0x24);
  new_var[1] = *((s32 *) (((s8 *) temp_v1) + 8));
  new_var[2] = *((s32 *) (((s8 *) temp_v1) + 4));
  if (FUN_00143870(&new_var[0], temp_a1_2, temp_a2) != 0)
  {
    *((s32 (**)(u8 *, u8 *)) (((s8 *) arg0) + 0x10)) = FUN_002abfc0;
    return 3;
  }
  *((s32 (**)(u8 *, u8 *)) (((s8 *) arg0) + 0x10)) = (u8 *) 0;
  return 1;
}
