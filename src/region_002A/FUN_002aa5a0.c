#include "m2c_prelude.h"

extern M2C_UNK D_002AA560[];
extern M2C_UNK D_004708F0;
extern f32 D_004708F8;

s32 FUN_002aa5a0(u8 *arg0)
{
  f32 *temp_v0;
  u8 *temp_a0;
  *((M2C_UNK **) (((s8 *) arg0) + 0x10)) = &(*D_002AA560);
  *((s32 *) ((u8 *) &D_004708F0 + ((*((s32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0)))) + 0))) * 4))) = 0;
  temp_a0 = *((u8 **) (((s8 *) arg0) + 0));
  if ((*((s32 *) (((s8 *) temp_a0) + 0xC))) != 3)
  {
    temp_v0 = (f32 *) ((u8 *) &D_004708F0 + ((*((s32 *) (((s8 *) temp_a0) + 0))) * 4));
    *temp_v0 += D_004708F8;
  }
  return 3;
}
