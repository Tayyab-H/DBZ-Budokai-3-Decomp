#include "m2c_prelude.h"

extern s8 D_005ABA80[0x100000];
extern s32 FUN_002ade10(u8 *, u8 *);

s32 FUN_002ae2d0(void *arg0, void *arg1)
{
  s8 *t1;
  s8 *a2;
  s8 *a1;
  t1 = *((s8 **) (((s8 *) arg1) + 0x2C));
  a1 = D_005ABA80 + ((*(*((s32 **) arg0))) * 0x8380);
  a2 = a1 + ((*((s32 *) (t1 + 8))) * 0x20E0);
  if ((*((s32 *) (t1 + 4))) != 0)
  {
    *((void **) (((s8 *) arg0) + 0x14)) = &FUN_002ade10;
    *(((s8 *) arg0) + 0x28) = (s8) (*((s32 *) (t1 + 8)));
    *(((s8 *) arg0) + 0x29) = (s8) (*((s32 *) (t1 + 0)));
    *((s8 *) (a2 + 0x20D4)) = 1;
    *((s32 *) (a2 + 0x20D8)) = 0x3F800000;
  }
  else
  {
    if (((s32 *) arg0)[(((((5 & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF] == ((s32) (&FUN_002ade10)))
    {
      ((s32 *) arg0)[5] = 0;
    }
    *((s8 *) (a2 + 0x20D4)) = 0;
  }
  return 1;
}

