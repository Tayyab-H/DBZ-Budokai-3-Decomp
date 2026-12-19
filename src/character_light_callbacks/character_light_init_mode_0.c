#include "m2c_prelude.h"

void character_light_init_mode_0(void *arg0, void *arg1)
{
  u8 *src;
  u8 *dst;
  *((s32 *) (((s8 *) arg0) + 4)) = 0;
  if ((*((s32 *) (((s8 *) arg1) + 0x20))) != 0)
  {
    *((s32 *) (((s8 *) arg0) + 0xC)) = 1;
    return;
  }
  dst = arg0;
  *((s32 *) (((s8 *) dst) + 0xC)) = 0;
  dst = *((u8 **) dst);
  dst = dst + 0x10;
  src = ((u8 *) arg1) + 0x10;
  /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
}

