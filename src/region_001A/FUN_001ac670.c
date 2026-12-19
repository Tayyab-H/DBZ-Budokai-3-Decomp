#include "m2c_prelude.h"

M2C_UNK FUN_002cf650();
M2C_UNK FUN_002cfd70();
M2C_UNK memcpy_00125740();
M2C_UNK set_render_feature_bit_0();
M2C_UNK update_character_audio_resource_transition_routes();
extern s32 D_004704D4;
extern u8 *D_00470570;
extern M2C_UNK D_00492FC0[];

void FUN_001ac670(s32 arg0)
{
  s16 temp_a0;
  s8 *new_var;
  s32 var_a2;
  s32 var_a1;
  s32 var_s1;
  u8 *temp_s2;
  u8 *temp_v0;
  u8 *var_s0;
  temp_s2 = D_00470570;
  if (arg0 != 0)
  {
    new_var = (s8 *) temp_s2;
    var_a2 = 0;
    if ((*((s16 *) (new_var + 0x8944))) != 0)
    {
      var_a1 = 0;
      do
      {
        temp_v0 = (unsigned char *) (D_004704D4 + var_a1);
        if ((*((s32 *) (((s8 *) temp_v0) + 0xC))) != 0)
        {
          *((s32 *) (((s8 *) temp_v0) + 0xC)) = 2;
        }
        var_a2 += 1;
        var_a1 += 0x5C;
      }
      while (var_a2 < 2);
    }
    else
    {
      if ((*((s8 *) (new_var + 0x8AB4))) == 0)
      {
        var_s1 = 0;
        if (0 < (*((s32 *) (new_var + 0x88D8))))
        {
          var_a1 = 0;
          var_s0 = temp_s2;
          do
          {
            temp_a0 = *((s16 *) (((s8 *) var_s0) + 0x1BD4));
            temp_v0 = var_s0 + 0x830;
            if ((0 - 1) < temp_a0)
            {
              memcpy_00125740((u8 *) &D_00492FC0[0] + (temp_a0 * 0xB8), temp_v0 + 0x1EFC, 0xB8);
            }
            var_s1 += 1;
            var_s0 += 0x2020;
          }
          while (var_s1 < (*((s32 *) (new_var + 0x88D8))));
        }
      }
    }
    update_character_audio_resource_transition_routes(0);
    set_render_feature_bit_0(0);
    FUN_002cf650(0);
  }
  *((s8 *) (((s8 *) D_00470570) + 0x8975)) = 0;
  FUN_002cfd70();
}




