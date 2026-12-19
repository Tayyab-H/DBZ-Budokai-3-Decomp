#include "m2c_prelude.h"

M2C_UNK set_render_record_value(int, int, float);
extern void *D_00470934;
extern void FUN_002d7310();
extern void FUN_002dd180();
extern void FUN_002df930();

void FUN_002d6f40(void)
{
  void *temp_s0;
  temp_s0 = D_00470934;
  *((s32 *) (((s8 *) temp_s0) + 0x3A4)) = 0;
  *((void **) (((s8 *) temp_s0) + 0x344)) = (void *) (&FUN_002dd180);
  *((s32 *) (((s8 *) temp_s0) + 0x368)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x360)) = 0;
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x264)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0xB4)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0xB8)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0xBC)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0xC0)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x268)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x26C)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x270)), 1, 0.0f);
  *((void **) (((s8 *) temp_s0) + 0x348)) = (void *) (&FUN_002d7310);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x4C)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x50)), 1, 0.0f);
  *((s32 *) (((s8 *) temp_s0) + 0x3A4)) = 0x41C80000;
  {
    void *ptr = (void *) (*((u32 *) (((s8 *) temp_s0) + 0x320)));
    void *val;
    val = (void *) &FUN_002df930;
    if (&FUN_002df930 == 0) val = (void *) 0;
    else val = (void *) &FUN_002df930;
    *((void **) (((s8 *) ptr) + 0x1C)) = val;
  }
}

