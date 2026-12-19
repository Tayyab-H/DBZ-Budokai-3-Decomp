#include "m2c_prelude.h"

void * acquire_render_record_buffer(f32 arg0, s32 arg1);
M2C_UNK memset_001258f8();
extern f32 D_0047042C;
extern f32 D_00470430;

void FUN_0027e9c0(void *arg0)
{
  void *temp_v0;
  *((void **) (((s8 *) arg0) + 0x38)) = (temp_v0 = acquire_render_record_buffer(0.0f, 0));
  memset_001258f8(temp_v0, 0, 0x60);
  *((s32 *) (((s8 *) temp_v0) + 4)) = 1;
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = -1;
  *((s16 *) (((s8 *) temp_v0) + 0x18)) = -1;
  *((s32 *) (((s8 *) temp_v0) + 0x20)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x24)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x28)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x2C)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_v0) + 0x34)) = 0;
  *((f32 *) (((s8 *) temp_v0) + 0x3C)) = (f32) D_00470430;
  *((s32 *) (((s8 *) temp_v0) + 0x30)) = 0;
  *((f32 *) (((s8 *) temp_v0) + 0x38)) = (f32) D_0047042C;
  *((s32 *) (((s8 *) temp_v0) + 0x50)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x54)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x58)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x5C)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 8)) = 1;
}

