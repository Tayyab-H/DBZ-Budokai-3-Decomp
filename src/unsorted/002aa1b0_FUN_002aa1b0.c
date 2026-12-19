#include "m2c_prelude.h"

M2C_UNK dispatch_registered_resource_format();
M2C_UNK initialize_view_transform_parameters();
M2C_UNK release_file_work_reference();
extern f32 D_004708F8;
extern M2C_UNK D_005BC180[];

void FUN_002aa1b0(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 temp_a0;
  u8 *temp_s2;
  temp_s2 = ((u8 *) D_005BC180) + (arg0 * 0x160) + (arg1 * 0xB0);
  temp_a0 = *((s32 *) (((s8 *) temp_s2) + 0));
  if (temp_a0 != 0)
  {
    release_file_work_reference(temp_a0, arg1);
  }
  *((s32 *) (((s8 *) temp_s2) + 0)) = arg2;
  *((s32 *) (((s8 *) temp_s2) + 4)) = arg3;
  dispatch_registered_resource_format(*((s32 *) (((s8 *) temp_s2) + 4)));
  initialize_view_transform_parameters(((u8 *) temp_s2) + 0x20);
  *((s32 *) (((s8 *) temp_s2) + 8)) = 0;
  *((s32 *) (((s8 *) temp_s2) + 0xC)) = 0;
  *((f32 *) (((s8 *) temp_s2) + 0x10)) = (f32) D_004708F8;
  *((s32 *) (((s8 *) temp_s2) + 0x14)) = 0;
}

