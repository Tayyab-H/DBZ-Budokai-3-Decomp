#include "m2c_prelude.h"

M2C_UNK configure_character_audio_resource_request();
extern void *D_00470570;

s32 FUN_001cc1b0(void *arg0, void *arg1)
{
  f32 temp_f0;
  u8 *var_v1;
  f32 var_f1;
  int new_var4;
  s32 var_a0;
  s8 *new_var6;
  long new_var3;
  s32 var_a1;
  s32 *new_var;
  f32 new_var5;
  s32 var_s1;
  f32 new_var2;
  void *temp_v1;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (s32 *) (((s8 *) arg1) + 0);
  var_a1 = *((s32 *) (((s8 *) temp_v1) + 4));
  new_var3 = *((s32 *) temp_v1);
  new_var6 = (s8 *) D_00470570;
  switch (var_a1)
  {
    case -1:
      var_a1 = 0x6A;
      break;

    case -2:
      var_a1 = 0x6B;
      break;

  }

  new_var2 = *((f32 *) (new_var6 + 0x61C));
  var_s1 = 2;
  var_f1 = new_var2;
  new_var4 = 0;
  var_a0 = 3;
  var_v1 = D_00470570;
  var_v1 = ((u8 *) var_v1) + 0x60;
  do
  {
    new_var5 = *((f32 *) (((s8 *) var_v1) + 0x5DC));
    temp_f0 = new_var5;
    if (!(var_f1 <= temp_f0))
    {
      var_f1 = temp_f0;
      var_s1 = var_a0;
    }
    var_a0 += 1;
    var_v1 += 0x20;
  }
  while (var_a0 < 5);
  var_v1 = D_00470570;
  configure_character_audio_resource_request((((u8 *) var_v1) + (var_s1 << 5)) + 0x5C4, var_a1, new_var3, -1);
  *new_var = var_s1;
  return 1;
}






