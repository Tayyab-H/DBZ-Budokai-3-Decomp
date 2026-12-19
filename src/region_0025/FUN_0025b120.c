#include "m2c_prelude.h"

M2C_UNK FUN_0025a130();
extern u8 *D_00470570;
extern u8 *D_0058D4F4[64];

s32 FUN_0025b120(void *arg0, u8 *arg1)
{
  s32 temp_s1;
  u8 *temp_s0;

  temp_s0 = D_0058D4F4[0];
  temp_s1 = *(*((s32 **) (((s8 *) arg1) + 0x2C)));
  FUN_0025a130(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470570) + 0x8934)))) + 0x1350)), *((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470570) + 0x8938)))) + 0x1350)));
  if (temp_s0 != ((void *) 0))
  {
    *((f32 *) (((s8 *) temp_s0) + 0x40)) = (f32) temp_s1;
  }
  if (D_0058D4F4[0] != ((void *) 0))
  {
    *((s32 *) (((s8 *) D_0058D4F4[0]) + 0x3C)) = 0x42C80000;
  }
  return 1;
}
