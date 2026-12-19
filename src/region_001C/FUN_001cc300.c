#include "m2c_prelude.h"

M2C_UNK configure_character_audio_resource_request();
u8 * register_tcb();
M2C_UNK retire_tcb_record();
extern M2C_UNK D_001CAFD0[];
extern M2C_UNK D_001CB020[];
extern M2C_UNK D_004692B0[];
extern u8 *D_00470570;

s32 FUN_001cc300(u8 **arg0, u8 *arg1)
{
  u8 *new_var4;
  f32 var_f1;
  s32 temp_s2;
  f32 new_var5;
  f32 temp_f0;
  s32 temp_s5;
  s32 *new_var3;
  s32 var_a1;
  s32 var_s4;
  u32 var_s3;
  u8 *temp_a0;
  s8 *new_var;
  u8 *temp_s0;
  u8 *temp_v0;
  u8 *temp_v0_2;
  s32 new_var6;
  u8 *temp_v1;
  u8 **new_var2;
  u8 *var_a0;
  new_var4 = D_00470570;
  temp_v1 = *((u8 **) (((s8 *) arg1) + 0x2C));
  temp_s0 = new_var4;
  var_s4 = *((s32 *) (((s8 *) temp_v1) + 8));
  temp_s2 = *((s32 *) (((s8 *) temp_v1) + 0));
  temp_s5 = *((s32 *) (((s8 *) temp_v1) + 4));
  switch (var_s4)
  {
    case -1:
      var_s4 = 0x6A;
      break;
    case -2:
      var_s4 = 0x6B;
      break;
  }
  temp_v0 = *arg0;
  temp_v0_2 = register_tcb(&(*D_001CB020), 0, *((s32 *) (((s8 *) temp_v0) + 0x10)), *((s32 *) (((s8 *) temp_v0) + 0x14)), *((s32 *) (((s8 *) temp_v0) + 0x18)), D_004692B0);
  new_var2 = (u8 **) (((s8 *) temp_v0_2) + 0x3C);
  *((s32 *) (((s8 *) temp_v0_2) + 0x30)) = 0;
  *((f32 *) (((s8 *) temp_v0_2) + 0x34)) = (f32) temp_s2;
  *((M2C_UNK **) (((s8 *) temp_v0_2) + 0x38)) = &(*D_001CAFD0);
  var_s3 = 2;
  var_a1 = 3;
  var_a0 = temp_s0 + 0x60;
  new_var5 = *((f32 *) (((s8 *) temp_s0) + 0x61C));
  var_f1 = new_var5;
  do
  {
    temp_f0 = *((f32 *) (((s8 *) var_a0) + 0x5DC));
    if (!(var_f1 <= temp_f0))
    {
      var_f1 = temp_f0;
      var_s3 = var_a1;
    }
    var_a1 += 1;
    var_a0 += 0x20;
  }
  while (var_a1 < 5);
  *new_var2 = (u8 *) ((D_00470570 + (var_s3 << 5)) + 0x5C4);
  configure_character_audio_resource_request(*new_var2, var_s4, temp_s5, -1);
  new_var4 = D_00470570;
  temp_a0 = temp_v0_2 + 0x30;
  if ((*((s32 *) (((s8 *) new_var4) + 0x88EC))) == 0)
  {
    *(s32 *) temp_a0 += 1;
    if (!((((f32) (*((s32 *) temp_a0))) * (*((f32 *) (((s8 *) new_var4) + 0x88F0)))) < (*((f32 *) (((s8 *) temp_a0) + 4)))))
    {
      (*((M2C_UNK (**)(u8 *)) (((s8 *) temp_a0) + 8)))(temp_v0_2);
      retire_tcb_record(temp_v0_2);
    }
  }
  *((s32 *) (((s8 *) arg1) + 0)) = var_s3;
  return 1;
}









