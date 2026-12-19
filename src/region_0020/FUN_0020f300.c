#include "m2c_prelude.h"

extern u8 D_00568C90[];

void FUN_0020f300(s32 arg0, s32 arg1)
{
  unsigned int temp_v1;
  s32 new_var;
  void *temp_a2;
  temp_a2 = D_00568C90 + ((arg0 * 0x85) << 6);
  *((s32 *) (((s8 *) temp_a2) + 0x2100)) = (s32) (arg1 | 0x10000);
  temp_v1 = *((s32 *) (((s8 *) temp_a2) + 0x2100));
  *((f32 *) (((s8 *) temp_a2) + 0x20F8)) = (f32) (*((s32 *) (((s8 *) (((temp_v1 & 0xFFFF) * 0x10) + (*((s32 *) (((s8 *) (*((void **) (((s8 *) (((((*((s32 *) (((s8 *) temp_a2) + 0x2100))) >> 0x10) - 1) * 4) + ((0, new_var = *((s32 *) (((s8 *) temp_a2) + 0x9C)))))) + 0x46C)))) + 0x14))))) + 8)));
}



