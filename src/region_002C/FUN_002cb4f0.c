#include "m2c_prelude.h"

M2C_UNK dispatch_character_operation_callback();
extern void *D_0047091C;

void FUN_002cb4f0(void)
{
  struct {
    s32 w;
    s32 pad;
    u16 h0;
    u16 h1;
  } args;
  s8 temp_a0;
  void *temp_s0;
  temp_s0 = D_0047091C;
  *((s32 *) (((s8 *) temp_s0) + 0xC)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0xC))) + 1);
  args.w = 3;
  args.h0 = 0;
  args.h1 = 0;
  dispatch_character_operation_callback(0, &args);
  temp_a0 = *((s8 *) (((s8 *) temp_s0) + 0x30));
  if (temp_a0 >= 0)
  {
    *((s16 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) temp_s0) + 0)))) + 0x1CF4)))) + 0x14)) = (s16) temp_a0;
  }
}

