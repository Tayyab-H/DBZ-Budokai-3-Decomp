#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cbee0(void *arg0, void *arg1)
{
  s32 *p = *((s32 **) (((s8 *) arg1) + 0x2C));
  s32 a = p[0];
  s32 b = p[1];
  s32 c = p[2];
  s32 **new_var;
  s32 d = p[3];
  if (b >= 0)
  {
    s32 base = *((s32 *) ((((((s8 *) ((d << 2) + D_00470570)) + 0x18934) - 0x10000) + 0x10000) - 0x10000));
    s32 *q = *(*((s32 ***) (((s8 *) (base + (c * 0x680))) + 0xB88)));
    if (((!D_00470570) && (!D_00470570)) && (!D_00470570))
    {
    }
    new_var = &q;
    (*new_var)[b * 2 + 2] = a;
  }
  return 1;
}

