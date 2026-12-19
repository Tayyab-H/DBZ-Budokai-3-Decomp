#include "m2c_prelude.h"

M2C_UNK FUN_0020d780();
extern void (*D_00469CC4[])(void *);
extern void (*D_00469CC8[])(void *);

void FUN_002174c0(void *arg0)
{
  s8 *p = (s8 *) arg0;
  s32 buf[4];
  FUN_0020d780(buf);
  *((s16 *) (p + 0x20)) = 0x15;
  *((s16 *) (p + 0x22)) = 0;
  *((s16 *) (p + 0x24)) = 0;
  D_00469CC4[0](p);
  *((s16 *) (p + 0x20)) = 5;
  *((s32 *) (p + 0x28)) = 0x3F800000;
  D_00469CC8[0](p);
  *((s32 **) (p + 4)) = buf;
  *((s16 *) (p + 0x20)) = 0x16;
  D_00469CC4[0](p);
}
