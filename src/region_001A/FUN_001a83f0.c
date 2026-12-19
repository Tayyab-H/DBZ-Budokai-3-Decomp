#include "m2c_prelude.h"

s32 FUN_001b0d10();
u8 * register_tcb();
extern void FUN_001a81f0();
extern u8 D_004681C0[];

void FUN_001a83f0(u8 *arg0)
{
  u8 *temp_v0;
  u8 *record;
  if ((FUN_001b0d10() == 4) && ((record = register_tcb(&FUN_001a81f0, 0, 0x5501, 0x20, 0x20000010, D_004681C0), record != ((void *) 0))))
  {
    temp_v0 = record + 0x30;
    /* VU0 macro code */
asm {
sqc2 vf0, 0(temp_v0)
}
    if (arg0 != ((void *) 0))
    {
      {
        u8 *vu_ptr0 = (u8 *) (temp_v0 + 0x10);
        /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(vu_ptr0)
}
      }
      *((float *) (temp_v0 + 0x20)) = *((float *) (arg0 + 0x14));
      *((float *) (temp_v0 + 0x24)) = *((float *) (arg0 + 0x10));
      return;
    }
    *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0x3FE66666;
    *((s32 *) (((s8 *) temp_v0) + 0x18)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x1C)) = 0x3F800000;
    *((M2C_UNK32 *) (((s8 *) temp_v0) + 0x20)) = 0x3F4CCCCD;
    *((M2C_UNK32 *) (((s8 *) temp_v0) + 0x24)) = 0x3F19999A;
  }
}

