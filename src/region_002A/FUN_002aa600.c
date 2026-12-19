#include "m2c_prelude.h"

extern M2C_UNK D_005BC9E0[];

s32 FUN_002aa600(s32 **arg0, u8 *arg1)
{
  u8 *temp_a2;
  u8 *temp_v1;
  u8 *temp_v1_2;
  u8 *temp_v1_3;
  temp_v1 = *((u8 **) (((s8 *) arg1) + 0x2C));
  temp_v1_2 = ((*((s32 *) (((s8 *) temp_v1) + 4))) * 0xD0) + ((temp_a2 = &(*D_005BC9E0)) + ((*(*arg0)) * 0x1A0));
  temp_a2 = *((u8 **) (((s8 *) temp_v1_2) + 4));
  temp_v1_3 = temp_a2 + (*((s32 *) ((temp_a2 + (*((s32 *) (((s8 *) temp_a2) + 0x14)))) + ((*((s32 *) (((s8 *) temp_v1_2) + 8))) * 4))));
  if ((*((s32 *) (((s8 *) temp_v1) + 0))) == 0)
  {
    *((f32 *) (((s8 *) arg1) + 0x40)) = (f32) (*((s16 *) (((s8 *) temp_v1_3) + 0x10)));
  }
  else
  {
    *((f32 *) (((s8 *) arg1) + 0x40)) = (f32) (*((s16 *) (((s8 *) temp_v1_3) + 0x12)));
  }
  return 1;
}

