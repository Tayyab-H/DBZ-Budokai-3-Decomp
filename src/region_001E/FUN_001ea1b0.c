#include "m2c_prelude.h"

void FUN_001437e0(s32 *p);
void FUN_00144c00(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void memset_001258f8(void *p, s32 v, s32 n);

void FUN_001ea1b0(void)
{
  s32 buf[16];
  memset_001258f8(buf, 0, 0x40);
  buf[0] = 0;
  buf[1] = 0x2D000;
  buf[2] = 0x55000;
  buf[15] = 0x2D000;
  buf[3] = 0xDC000;
  buf[4] = 0x147800;
  FUN_001437e0(buf);
  FUN_00144c00(3, 3, 0x50A, 0x50A, 0, 0);
}

