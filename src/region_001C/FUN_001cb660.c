#include "m2c_prelude.h"

s32 test_character_animation_event_condition();
extern s16 D_00469290[];
extern u8 *D_00470570;

s32 FUN_001cb660(void *arg0, s32 *arg1)
{
  u8 *temp_s2;
  s16 *var_s1;
  s16 *new_var2;
  s32 var_v1;

  temp_s2 = *((u8 **) (((s8 *) D_00470570) + 0x8934));
  *arg1 = -1;
  var_s1 = &(*(new_var2 = D_00469290));
  var_v1 = *new_var2;
  if (var_v1 != -1)
  {
    do
    {
      if (*((s32 *) (temp_s2 + 0x1CFC)) == var_v1 && test_character_animation_event_condition(temp_s2, var_s1[1], 2) != 0)
      {
        *arg1 = var_s1[1];
        break;
      }
      var_s1 += 2;
      var_v1 = *var_s1;
    } while (var_v1 != -1);
  }
  return 1;
}
