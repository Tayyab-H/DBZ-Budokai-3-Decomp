#include "m2c_prelude.h"

void configure_character_audio_resource_request(u8 *a, s32 b, s32 c, s32 d);
u8 * register_tcb(void *a, s32 b, s32 c, s32 d, s32 e, void *f);
void retire_tcb_record(u8 *a);
extern M2C_UNK D_001CAFD0[];
extern M2C_UNK D_001CB020[];
extern u8 *D_00470570;
extern M2C_UNK D_004692B0[];

typedef struct { s32 cnt; f32 lim; void (*fn)(u8 *); } Sub;

s32 FUN_001cc4b0(u8 **arg0, s32 *arg1)
{
  s32 temp_s3;
  s32 temp_s2;
  s32 temp_v0_2;
  s32 var_s0;
  s32 var_s1;
  Sub *temp_a0;
  u8 *temp_v0;
  u8 *temp_v0_3;
  u8 *temp_v0_4;
  u8 *temp_v1;
  u8 *g;
  temp_v0 = *((u8 **) (((s8 *) arg1) + 0x2C));
  temp_s3 = *((s32 *) (((s8 *) temp_v0) + 0));
  temp_s2 = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_v0_2 = *((s32 *) (((s8 *) temp_v0) + 8));
  if (temp_v0_2 < 0)
  {
    var_s0 = -temp_v0_2;
    var_s1 = 2;
  }
  else
  {
    temp_v1 = ((u8 **) (D_00470570 + 0x8934))[temp_v0_2];
    var_s1 = (*((s32 *) (((s8 *) temp_v1) + 0x1350))) + 3;
    var_s0 = *((s32 *) (((s8 *) temp_v1) + 0xB9C));
  }
  temp_v0_3 = *arg0;
  temp_v0_4 = register_tcb(D_001CB020, 0, *((s32 *) (temp_v0_3 + 0x10)), *((s32 *) (temp_v0_3 + 0x14)), *((s32 *) (temp_v0_3 + 0x18)), D_004692B0);
  *((s32 *) (temp_v0_4 + 0x30)) = 0;
  *((f32 *) (temp_v0_4 + 0x34)) = (f32) temp_s3;
  *((M2C_UNK **) (temp_v0_4 + 0x38)) = D_001CAFD0;
  *((u8 **) (temp_v0_4 + 0x3C)) = (D_00470570 + (var_s1 << 5)) + 0x5C4;
  configure_character_audio_resource_request(*((u8 **) (temp_v0_4 + 0x3C)), var_s0, temp_s2, -1);
  g = D_00470570;
  temp_a0 = (Sub *) (temp_v0_4 + 0x30);
  if (*((s32 *) (g + 0x88EC)) == 0)
  {
    temp_a0->cnt++;
    if (!(((f32) temp_a0->cnt) * *((f32 *) (g + 0x88F0)) < temp_a0->lim))
    {
      temp_a0->fn(temp_v0_4);
      retire_tcb_record(temp_v0_4);
    }
  }
  *arg1 = var_s1;
  return 1;
}
