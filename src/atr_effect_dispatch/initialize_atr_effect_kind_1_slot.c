#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern s64 D_004563E0[];
extern s32 D_00470130;
extern s8 D_004703F4;
extern u8 *D_00470570;

typedef struct { f32 v[4]; } Vec4 __attribute__((aligned(16)));

void initialize_atr_effect_kind_1_slot(u8 *arg0)
{
  f32 var_f1;
  u8 *temp_s1;
  s16 temp_a3;
  u8 *temp_s0;
  u8 *temp_s4;
  u8 *temp_s3;
  temp_a3 = *((s16 *) (arg0 + 0x3E));
  temp_s0 = *((u8 **) (arg0 + 0));
  temp_s1 = (u8 *) (D_00470130 + (temp_a3 * 0xF80));
  temp_s4 = temp_s1 + 0xF40;
  temp_s3 = temp_s1 + 0xF00;
  memset_001258f8(temp_s1, 0, 0xF80, temp_a3);
  *((u8 **) (temp_s1 + 0x34)) = temp_s4;
  *((u8 **) (temp_s4 + 0x38)) = temp_s1;
  *((u8 **) (temp_s1 + 0x38)) = temp_s3;
  *((u8 **) (temp_s3 + 0x34)) = temp_s1;
  {
    u8 *vu_src = (u8 *) (*(u8 **) ((arg0 + 0xC)));
    u8 *vu_dst = (u8 *) (temp_s1);
    /* VU0 macro code */
    asm {
lqc2 vf1, 0(vu_src)
sqc2 vf1, 0(vu_dst)
}
  }
  if (D_00470570 != 0)
  {
    var_f1 = *((f32 *) (D_00470570 + 0x88F0));
  }
  else if (D_004703F4 != 3)
  {
    var_f1 = 1.0f;
  }
  else
  {
    var_f1 = 1.2f;
  }
  *((f32 *) (temp_s1 + 0x30)) = (f32) *(s32 *) (temp_s0 + 0x5C) * var_f1;
  *((s32 *) (temp_s1 + 0x3C)) = 0;
  *((s16 *) (arg0 + 0x5C)) = 1;
  *((s32 *) (arg0 + 0x40)) += 1;
  *((s64 *) (arg0 + 0x30)) = D_004563E0[*(s32 *) (temp_s0 + 0x78)];
  if (*(s32 *) (temp_s0 + 0x40) > 4)
  {
    *((s32 *) (temp_s0 + 0x40)) = 4;
  }
  *((s64 *) (arg0 + 0x50)) = D_004563E0[*(s32 *) (temp_s0 + 0x40)];
}
