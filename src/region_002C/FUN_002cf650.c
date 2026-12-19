#include "m2c_prelude.h"

typedef struct {
  u8 pad[0x10];
  float f10;
  s32 x14;
  u8 pad2[0x10];
} S28;

void FUN_001444e0(s32 a, s32 b, float f);
extern S28 D_005C2060[];

void FUN_002cf650(int arg0)
{
  s32 i;
  S28 *p = D_005C2060;
  for (i = 0; i < 2; i++, p++)
  {
    if (p->x14 != 0)
    {
      if (arg0 != 0)
        FUN_001444e0(p->x14, 0, 0.0f);
      else
        FUN_001444e0(p->x14, 0, p->f10);
    }
  }
}
