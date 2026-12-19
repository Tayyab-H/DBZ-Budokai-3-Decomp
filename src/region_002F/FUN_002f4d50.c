#include "m2c_prelude.h"

void * acquire_render_record_buffer(float arg0, s32 arg1);
M2C_UNK memset_001258f8();
extern void *D_00470970;

void FUN_002f4d50(void *arg0)
{
  s8 *new_var;
  void *temp_s3;
  s32 var_s2;
  void *temp_v0;
  u8 *var_s0;
  var_s2 = 0;
  temp_s3 = D_00470970;
  new_var = (s8 *) temp_s3;
  var_s0 = arg0;
  do
  {
    temp_v0 = (*((void **) (((s8 *) var_s0) + 4)) = acquire_render_record_buffer(0.0f, 0));
    memset_001258f8(temp_v0, 0, 0x60);
    var_s2 += 1;
    *((s32 *) (((s8 *) temp_v0) + 4)) = 3;
    var_s0 += 4;
    *((s32 *) (((s8 *) temp_v0) + 0x10)) = (s32) (*((s32 *) (new_var + 0xC)));
    *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0x6000;
    temp_s3 = ((s8 *) temp_v0) + 0x18;
    *((s16 *) temp_s3) = 2;
    *((s16 *) (((s8 *) temp_v0) + 0x1A)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 8)) = 1;
    *((s32 *) (((s8 *) temp_v0) + 0xC)) = 3;
    *((s32 *) (((s8 *) temp_v0) + 0x20)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x24)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x28)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x2C)) = 0x3F800000;
    *((s32 *) (((s8 *) temp_v0) + 0x34)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x3C)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x30)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x38)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x44)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x40)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x48)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x4C)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x50)) = 0x3F800000;
    *((s32 *) (((s8 *) temp_v0) + 0x54)) = 0x3F800000;
    *((s32 *) (((s8 *) temp_v0) + 0x58)) = 0x3F800000;
    *((s32 *) (((s8 *) temp_v0) + 0x5C)) = 0x3F800000;
  }
  while (var_s2 < 0x24);
}
