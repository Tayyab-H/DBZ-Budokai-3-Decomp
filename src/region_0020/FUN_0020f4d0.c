#include "m2c_prelude.h"

s32 FUN_0020b020();
M2C_UNK initialize_resource_mapping_storage();
M2C_UNK populate_resource_mapping_matches();
extern M2C_UNK D_00568C90[];

void FUN_0020f4d0(u8 *arg0)
{
  f32 temp_f0;
  s16 temp_a3;
  float new_var;
  s32 temp_v1;
  s8 *new_var2;
  u8 *temp_s0;
  temp_a3 = *((s16 *) (((s8 *) arg0) + 0x90));
  temp_s0 = ((u8 *) (&(*D_00568C90))) + (temp_a3 * 0x2140);
  *((s32 *) (((s8 *) (((u8 *) (&(*D_00568C90))) + (temp_a3 * 0x2140))) + 0x90)) = FUN_0020b020(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0x6C)))) + 0x1350)), *((s16 *) (((s8 *) arg0) + 0x9C)), *((s16 *) (((s8 *) arg0) + 0xA8)), temp_a3 * 0x85);
  new_var2 = (s8 *) temp_s0;
  initialize_resource_mapping_storage(temp_s0 + 0xA0, *((s32 *) (((s8 *) temp_s0) + 0x94)));
  populate_resource_mapping_matches(temp_s0 + 0xA0, 0, *((s32 *) (new_var2 + 0x90)));
  *((s32 *) (new_var2 + 0x2114)) = 0x10000;
  *((s32 *) (((s8 *) temp_s0) + 0x2110)) = 0x3F800000;
  new_var = 1.0f;
  temp_f0 = -new_var;
  *((f32 *) (((s8 *) temp_s0) + 0x2104)) = temp_f0;
  *((f32 *) (((s8 *) (((u8 *) (&(*D_00568C90))) + (temp_a3 * 0x2140))) + 0x2108)) = temp_f0;
  temp_v1 = *((s32 *) (new_var2 + 0x2114));
  *((f32 *) (((s8 *) (((u8 *) (&(*D_00568C90))) + (temp_a3 * 0x2140))) + 0x210C)) = (f32) (*((s32 *) (((s8 *) ((((u32) temp_v1 & 0xFFFF) * 16) + (*((s32 *) (((s8 *) (*((u8 **) ((((temp_v1 >> 0x10) - 1) << 2) + (s32) temp_s0 + 0xA4)))) + 0x14))))) + 8)));
}

