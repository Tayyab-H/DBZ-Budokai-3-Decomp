#include "m2c_prelude.h"

s32 find_character_state_pair_rule();
M2C_UNK prepare_character_render_state();
extern u8 *D_00470570;

void update_character_render_record_map(s32 arg0)
{
  s32 temp_v1;
  s32 var_a2;
  s32 var_s3;
  s32 var_s2;
  u8 *temp_s0;
  u8 *var_a1;
  s32 var_s1;
  u8 *var_a0;
  u8 *var_v1;
  u8 *var_v1_2;
  temp_s0 = D_00470570;
  if (arg0 != 0)
  {
    prepare_character_render_state();
    return;
  }
  temp_v1 = *((s32 *) (temp_s0 + 0x88D8));
  if (temp_v1 > (3 - 1))
  {
    var_a2 = 0;
    if (0 < (*((s32 *) (temp_s0 + 0x88D8))))
    {
      var_a1 = temp_s0;
      var_a0 = temp_s0;
      do
      {
        *((u8 **) (var_a0 + 0x8934)) = var_a1 + 0x830;
        var_a2++;
        var_a1 += 0x2020;
        var_a0 += 4;
      }
      while (var_a2 < (*((s32 *) (temp_s0 + 0x88D8))));
    }
    return;
  }
  var_s3 = 0;
  var_s2 = 0;
  var_s1 = 0;
  do
  {
    if (find_character_state_pair_rule(temp_s0 + 0x830, var_s1) != 0)
    {
      var_s3 = var_s1;
    }
    if (find_character_state_pair_rule(temp_s0 + 0x2850, var_s1) != 0)
    {
      var_s2 = var_s1;
    }
    var_s1 += 1;
  }
  while (var_s1 < 2);
  if (var_s3 < var_s2)
  {
    var_v1 = temp_s0 + 0x2850;
  }
  else
  {
    var_v1 = temp_s0 + 0x830;
  }
  *((u8 **) (temp_s0 + 0x8934)) = var_v1;
  if (var_s3 < var_s2)
  {
    var_v1_2 = temp_s0 + 0x830;
  }
  else
  {
    var_v1_2 = temp_s0 + 0x2850;
  }
  *((u8 **) (temp_s0 + 0x8938)) = var_v1_2;
}

