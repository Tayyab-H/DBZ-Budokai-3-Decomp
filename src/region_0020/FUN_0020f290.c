#include "m2c_prelude.h"

extern M2C_UNK D_00568C90[];

void FUN_0020f290(s32 arg0, s32 arg1)
{
  int new_var2;
  s32 temp_v1;
  unsigned int new_var;
  u8 *temp_a1;
  unsigned long long new_var3;
  temp_a1 = ((u8 *) D_00568C90) + ((arg0 * 0x85) << 6);
  *((s32 *) (((s8 *) temp_a1) + 0x2114)) = (s32) (arg1 | 0x10000);
  temp_v1 = *((s32 *) (((s8 *) temp_a1) + 0x2114));
  new_var = 0x10;
  new_var2 = (arg0 * 0x85) << 6;
  new_var3 = new_var2;
  *((f32 *) (((s8 *) temp_a1) + 0x210C)) = (f32) (*((s32 *) (((s8 *) (((temp_v1 & 0xFFFF) * new_var) + (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) ((((temp_v1 >> 0x10) - 1) * 4) + ((s8 *) (((u8 *) D_00568C90) + new_var3)))) + 0xA4)))) + 0x14))))) + 8)));
}


