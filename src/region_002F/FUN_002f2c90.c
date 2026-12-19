#include "m2c_prelude.h"

void * acquire_render_record_buffer(s32 arg0, float arg1);
M2C_UNK memset_001258f8();
extern void *D_0047096C;

void FUN_002f2c90(void *arg0)
{
  void *temp_s1;
  s8 *new_var;
  temp_s1 = D_0047096C;
  new_var = acquire_render_record_buffer(0, 0.0f);
  *((void **) (((s8 *) arg0) + 0x24)) = new_var;
  new_var = (s8 *) new_var;
  memset_001258f8(new_var, 0, 0x60);
  *((s32 *) (new_var + 4)) = 3;
  *((s32 *) (new_var + 0x10)) = (s32) (*((s32 *) (((s8 *) temp_s1) + 0x10)));
  *((s32 *) (new_var + 0x14)) = 0x5000;
  *((s16 *) (new_var + 0x18)) = 1;
  *((s16 *) (new_var + 0x1A)) = 0;
  *((s32 *) (new_var + 0x20)) = 0;
  *((s32 *) (new_var + 0x24)) = 0;
  *((s32 *) (new_var + 0x28)) = 0;
  *((s32 *) (new_var + 0x2C)) = 0x3F800000;
  *((s32 *) (new_var + 0x34)) = 0;
  *((s32 *) (new_var + 0x3C)) = 0;
  *((s32 *) (new_var + 0x30)) = 0;
  *((s32 *) (new_var + 0x38)) = 0;
  *((s32 *) (new_var + 0x44)) = 0;
  *((s32 *) (new_var + 0x40)) = 0;
  *((s32 *) (new_var + 0x48)) = 0;
  *((s32 *) (new_var + 0x4C)) = 0;
  *((s32 *) (new_var + 0x50)) = 0x3F800000;
  *((s32 *) (new_var + 0x54)) = 0x3F800000;
  *((s32 *) (new_var + 0x58)) = 0x3F800000;
  *((s32 *) (new_var + 0x5C)) = 0x3F800000;
}


