#include "m2c_prelude.h"

extern void retire_tcb_record(void *);
extern void scale_vector4(f32, f32 *, const f32 *);
extern f32 squared_length_xyz(const f32 *);
extern u8 *D_00470570;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44], gap at: 0x8. */
void FUN_001a81f0(u8 *arg0)
{
  u8 sp50[16];
  f32 temp_f0;
  f32 temp_f20;
  u8 *temp_s0;
  u8 *temp_s2;
  u8 *temp_v0;
  u8 *temp_v1;
  temp_s0 = D_00470570 + 0xA0;
  if ((*((s32 *) (((s8 *) D_00470570) + 0x88EC))) == 0)
  {
    temp_s2 = arg0 + 0x30;
    temp_v1 = arg0;
    scale_vector4((*((f32 *) (((s8 *) temp_v1) + 0x54))) * (*((f32 *) (((s8 *) D_00470570) + 0x88F0))), (f32 *)sp50, (const f32 *)(temp_v1+0x30));
    temp_v1 = temp_s2 + 0x10;
    {
      u8 *vu_ptr0 = (u8 *) (&sp50);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_v1)
lqc2 vf2, 0(vu_ptr0)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_v1)
}
    }
    scale_vector4(*((f32 *)(temp_s2+0x20)), (f32 *)(temp_s2+0x10), (const f32 *)(temp_s2+0x10));
    temp_v0 = (u8 *) (temp_s2 + 0x10);
    {
      u8 *vu_ptr0 = temp_v0;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_s2)
lqc2 vf2, 0(vu_ptr0)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_s2)
}
    }
    temp_v0 = temp_s0 + 0x1B0;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_v0)
lqc2 vf2, 0(temp_s2)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_v0)
}
    temp_f20 = squared_length_xyz((const f32 *)(temp_s2+0x10));
    temp_f0 = squared_length_xyz((const f32 *)temp_s2);
    if ((temp_f20 <= 0.000025f) && (temp_f0 <= 0.000025f))
    {
      retire_tcb_record(arg0);
    }
  }
}


