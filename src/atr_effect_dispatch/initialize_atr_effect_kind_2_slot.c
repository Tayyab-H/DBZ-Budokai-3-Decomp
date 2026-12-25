#include "m2c_prelude.h"

extern void *memset_001258f8(void *, s32, u32);
extern s64 D_004563E0[];
extern s32 D_00470130;

void initialize_atr_effect_kind_2_slot(u8 *arg0)
{
  u8 *temp_s1;
  s16 temp_a3;
  u8 *temp_s0;
  u8 *temp_s4;
  u8 *temp_s3;
  temp_a3 = *((s16 *) (arg0 + 0x3E));
  temp_s0 = *((u8 **) (arg0 + 0));
  temp_s1 = (u8 *) (D_00470130 + ((((u32)(s32)temp_a3 << 5) - (u32)(s32)temp_a3) << 7));
  temp_s4 = temp_s1 + 0xF40;
  temp_s3 = temp_s1 + 0xF00;
  memset_001258f8(temp_s1, 0, 0xF80);
  *((u8 **) (temp_s1 + 0x34)) = temp_s4;
  *((u8 **) (temp_s4 + 0x38)) = temp_s1;
  *((u8 **) (temp_s1 + 0x38)) = temp_s3;
  *((u8 **) (temp_s3 + 0x34)) = temp_s1;
  {
    u8 *vu_src = *((u8 **) (arg0 + 0xC));
    u8 *vu_dst = temp_s1;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_src)
sqc2 vf1, 0(vu_dst)
}
  }
  {
    u8 *vu_src = *((u8 **) (arg0 + 0x10));
    u8 *vu_dst = temp_s1 + 0x10;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_src)
sqc2 vf1, 0(vu_dst)
}
  }
  *((f32 *) (temp_s1 + 0x30)) = *((f32 *) (arg0 + 0x24));
  *((s32 *) (temp_s1 + 0x3C)) = 0;
  *((s16 *) (arg0 + 0x5C)) = 1;
  *((s32 *) (arg0 + 0x40)) += 1;
  *((s64 *) (arg0 + 0x30)) = D_004563E0[*((s32 *) (temp_s0 + 0x78))];
  if (*((s32 *)(temp_s0+0x40)) > 4)
    *((s32 *)(temp_s0+0x40))=4;
  *((s64 *) (arg0 + 0x50)) = D_004563E0[*((s32 *) ((*((u8 **) arg0)) + 0x40))];
}

