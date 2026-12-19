#include "m2c_prelude.h"

s32 audio_routes_all_report_state_0_or_5();
M2C_UNK cleanup_audio_routes();
extern s32 D_00470570;

void FUN_00218880(void)
{
  u8 *var_s1;
  int new_var2;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a1;
  new_var2 = 0;
  var_s1 = (u8 *) (D_00470570 + 0x5C4);
  do
  {
    temp_a0 = *((s32 *) (var_s1 + 8));
    if ((temp_a0 >= 0) && (temp_a0 < 5))
    {
      temp_a1 = *((s32 *) (var_s1 + 0xC));
      if ((temp_a1 == 3) && (audio_routes_all_report_state_0_or_5(temp_a0, temp_a1) != 0))
      {
        temp_a0_2 = *((s32 *) (var_s1 + 8));
        if ((temp_a0_2 >= 0) && (temp_a0_2 < 5))
        {
          cleanup_audio_routes(temp_a0_2);
        }
        temp_a0_3 = *((s32 *) (var_s1 + 8));
        if ((temp_a0_3 != 0) && (temp_a0_3 != 1))
        {
          *((s32 *) (var_s1 + 8)) = -1;
        }
        *((s32 *) (var_s1 + 0xC)) = 0;
        *((s32 *) (var_s1 + 0x10)) = 0;
        *((s16 *) (var_s1 + 0x14)) = -1;
        *((s16 *) (var_s1 + 0x16)) = -1;
        *((s32 *) (var_s1 + 0x18)) = 0xBF800000;
      }
    }
    new_var2 += 1;
    var_s1 += 0x20;
  }
  while (new_var2 < 5);
}
