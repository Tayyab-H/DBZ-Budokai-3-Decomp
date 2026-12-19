#include "m2c_prelude.h"

void FUN_002012b0(u8 *arg0)
{
  u8 *temp_a3;
  u8 *temp_a2;
  u8 *vu_ptr0;
  s32 temp_v1;
  temp_a2 = *((u8 **) (((s8 *) arg0) + 0xC));
  vu_ptr0 = (u8 *) (*((s32 *) (((s8 *) arg0) + 0x10)));
  temp_a3 = *((u8 **) (((s8 *) arg0) + 8));
  {
    u8 *vu_ptr1;
    u8 *vu_ptr2;
    temp_v1 = (int) (temp_a2 + 0x10);
    /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(temp_v1)
}
    vu_ptr1 = (u8 *) (*((s32 *) (((s8 *) arg0) + 0x14)));
    vu_ptr2 = temp_a2 + 0x20;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr1)
sqc2 vf1, 0(vu_ptr2)
}
  }
  *((f32 *) (((s8 *) temp_a2) + 0x50)) = (f32) (*((f32 *) (((s8 *) temp_a3) + 0x44)));
  *((f32 *) (((s8 *) temp_a2) + 0x54)) = (f32) (*((f32 *) (((s8 *) temp_a3) + 0x48)));
}



