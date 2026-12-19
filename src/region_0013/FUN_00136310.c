#include "m2c_prelude.h"

M2C_UNK emit_render_packet_state();
extern u8 D_0045F4E0[];
extern s32 D_00470228;
extern s32 D_00470290;
extern s32 D_00470294;
extern s32 D_00470298;
extern s32 D_0047029C;

void FUN_00136310(u8 *arg0, u8 *arg1)
{
  u8 *p;
  if ((D_0047029C == 0) && (D_00470298 >= 0x60))
  {
    emit_render_packet_state(-1);
  }
  p = (u8 *)(D_00470228 - 0x10);
  {
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(p)
}
  }
  {
    u8 *vu_ptr0 = p + 0x10;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg1)
sqc2 vf1, 0(vu_ptr0)
}
  }
  {
    u8 *vu_ptr2 = p + 0x20;
    u8 *vu_ptr1 = D_0045F4E0;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr1)
sqc2 vf1, 0(vu_ptr2)
}
  }
  D_00470228 = (s32)(p + 0x30);
  D_00470290 += 2;
  D_00470294 += 2;
  D_00470298 += 2;
}
