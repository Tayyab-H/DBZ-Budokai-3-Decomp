#include "m2c_prelude.h"

M2C_UNK release_file_work_reference();
extern f32 D_0047042C;
extern f32 D_00470430;
extern M2C_UNK D_005BC9E0[];

void FUN_002a9ae0(s32 arg0, unsigned int arg1, s32 arg2, s32 arg3)
{
  s32 temp_a0;
  u8 *temp_s0;
  M2C_UNK *new_var;
  temp_s0 = (&(*D_005BC9E0)) + (arg0 * 0x68);
  temp_s0 = (0, (arg1 * 0xD0) + temp_s0);
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0));
  if (temp_a0 != 0)
  {
    release_file_work_reference(temp_a0);
  }
  *((s32 *) (((s8 *) temp_s0) + 0)) = arg2;
  new_var = &(*D_005BC9E0);
  *((s32 *) (((s32 *) temp_s0) + 1)) = arg3;
  *((s32 *) (((s8 *) temp_s0) + 8)) = -1;
  *((s32 *) (((s8 *) temp_s0) + 0x10)) = 0x40000124;
  *((s32 *) (((s8 *) temp_s0) + 0x14)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x30)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x34)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x38)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_s0) + 0x40)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_s0) + 0x44)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_s0) + 0x48)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_s0) + 0x60)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x64)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x68)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x6C)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_s0) + 0x70)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x74)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x78)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x7C)) = 0x3F800000;
  *((f32 *) (((s8 *) temp_s0) + 0x80)) = (f32) (D_0047042C / 2.0f);
  *((f32 *) (((s8 *) temp_s0) + 0x84)) = (f32) (D_00470430 / 2.0f);
  *((s32 *) (((s8 *) temp_s0) + 0x90)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_s0) + 0x94)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_s0) + 0x98)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_s0) + 0x9C)) = 0x3F800000;
  *((s64 *) (((s8 *) temp_s0) + 0xC0)) = 0x44;
  *((s64 *) (((s8 *) temp_s0) + 0xC8)) = 0;
}



