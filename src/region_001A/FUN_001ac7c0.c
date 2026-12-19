#include "m2c_prelude.h"

M2C_UNK FUN_001a3610();
M2C_UNK FUN_002cf650();
M2C_UNK FUN_002cfd80();
M2C_UNK memcpy_00125740();
M2C_UNK release_character_animation_pending_request();
M2C_UNK release_character_animation_rpc_state_if_active();
M2C_UNK set_render_feature_bit_0();
M2C_UNK update_character_audio_resource_transition_routes();
extern s32 D_004704D4;
extern u8 *D_00470570;
extern M2C_UNK D_00492FC0[];

void FUN_001ac7c0(s32 arg1)
{
  s16 temp_a0;
  s8 *new_var;
  s8 *new_var2;
  u32 temp_a1;
  s32 var_a1;
  s32 var_a2;
  s32 var_s1;
  s32 var_s1_2;
  u8 *temp_s2;
  u8 *temp_s3;
  u8 *temp_v0;
  u8 *var_s0;
  s16 new_var3;
  u8 *var_s0_2;
  var_s1 = 0;
  temp_s3 = D_00470570;
  var_a2 = 0;
  if ((*((s16 *) (((s8 *) temp_s3) + 0x8944))) != 0)
  {
    var_a1 = 0;
    do
    {
      temp_v0 = (unsigned char *) (D_004704D4 + var_a1);
      if ((*((s32 *) (((s8 *) temp_v0) + 0xC))) != 0)
      {
        *((s32 *) (((s8 *) temp_v0) + 0xC)) = 3;
      }
      var_a1 += 0x5C;
      var_a2 += 1;
    }
    while (var_a2 < 2);
  }
  update_character_audio_resource_transition_routes(1, var_a1, var_a2);
  var_s1 = 0;
  new_var = (s8 *) temp_s3;
  if (0 < (*((s32 *) (new_var + 0x88D8))))
  {
    var_s0 = temp_s3;
    do
    {
      var_a1 = arg1;
      temp_a0 = *((s16 *) (((s8 *) var_s0) + 0x1BD4));
      if ((0 - 1) < temp_a0)
      {
        FUN_001a3610(temp_a0);
      }
      release_character_animation_rpc_state_if_active(var_s0 + 0x830);
      release_character_animation_pending_request(var_s0 + 0x830);
      var_s1 += 1;
      var_s0 += 0x2020;
    }
    while (var_s1 < (*((s32 *) (new_var + 0x88D8))));
  }
  if ((*((s8 *) (new_var + 0x8AB4))) == 0)
  {
    var_s1_2 = 0;
    temp_s2 = D_00470570;
    new_var2 = (s8 *) temp_s2;
    if (0 < (*((s32 *) (new_var2 + 0x88D8))))
    {
      var_s0_2 = temp_s2;
      do
      {
        new_var3 = *((s16 *) (((s8 *) var_s0_2) + 0x1BD4));
        temp_a1 = new_var3;
        temp_v0 = var_s0_2 + 0x830;
        if ((0 - 1) < new_var3)
        {
          memcpy_00125740(temp_v0 + 0x1EFC, (u8 *) &D_00492FC0[0] + (new_var3 * 0xB8), 0xB8);
        }
        var_s0_2 += 0x2020;
        var_s1_2 += 1;
      }
      while (var_s1_2 < (*((s32 *) (new_var2 + 0x88D8))));
    }
  }
  set_render_feature_bit_0(1);
  FUN_002cf650(1);
  if ((*((s8 *) (new_var + 0x8AB4))) == 0)
  {
    *((s8 *) (((s8 *) D_00470570) + 0x8975)) = 1;
    FUN_002cfd80(0);
  }
}







