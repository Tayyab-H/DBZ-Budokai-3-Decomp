#include "m2c_prelude.h"

extern f32 D_004708F8;
extern M2C_UNK D_005BC440[];

s32 FUN_002ac990(s32 **arg0, void *arg1)
{
  void *temp_a3;
  temp_a3 = *((void **) (((s16 *) arg1) + 0x16));
  *((f32 *) (((s32 *) ((((*((s32 *) (((s8 *) temp_a3) + 4))) + 1) * 0xC) + ((&D_005BC440) + ((((*(*arg0)) * 9) << 2) & 0xFFFFFFFF)))) + 0x5)) = (f32) ((*((f32 *) (((s8 *) temp_a3) + 0))) * D_004708F8);
  return 1;
}

