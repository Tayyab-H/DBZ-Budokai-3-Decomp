#include "m2c_prelude.h"

u8 *FUN_0020b020(void *, s16, s16);
void FUN_0025bac0(void *, void *);
s32 strncmp_00127e88(const void *, const void *, s32);
extern u8 D_0046AF70[];
extern u8 *D_00470000;

void FUN_0025bd40(u8 *arg0)
{
  u8 *data;
  u8 *entries;
  s32 i;
  s32 count = 0;
  u8 *entry;
  data = FUN_0020b020(*((void **) ((*((u8 **) (arg0 + 0x10))) + 0x1350)), *((s16 *) (arg0 + 0x14)), *((s16 *) (arg0 + 0x16)));
  if (strncmp_00127e88(data, D_0046AF70, 4) == 0)
  {
    u8 *dst;
    count = *((s32 *) (data + 8));
    entries = data + (*((s32 *) (data + 0xC)));
    dst = D_00470000;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(dst)
}
  }
  i = 0;
  goto test;
  loop:
  {
    entry = entries + ((s32) (((u32) i) * 0xB0));
    if (!((*((f32 *) (entry + 0x68))) <= 0.0f))
    {
      FUN_0025bac0(*((void **) (arg0 + 0x10)), entry);
    }
    i++;
  }

  test:
  if (i < count)
  {
    goto loop;
  }

}

