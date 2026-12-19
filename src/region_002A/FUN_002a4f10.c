#include "m2c_prelude.h"

void set_fade_step(f32);
extern f32 D_004703BC;
extern void *D_004708D0;

s32 FUN_002a4f10(void *arg0)
{
  s8 *p = (s8 *) D_004708D0;
  if (*(s32 *)(p + 0x144) == 1)
  {
    *(s32 *)((s8 *)arg0 + 0x10) = 0;
    *(s32 *)(p + 0x144) = 0;
    set_fade_step(0.01f * D_004703BC);
    return 1;
  }
  return 3;
}
