#include "m2c_prelude.h"

M2C_UNK FUN_001abd30();
s32 FUN_001e9190();
s32 FUN_001e91d0();
M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK enqueue_character_animation_state_value();
M2C_UNK finalize_character_animation_request();
M2C_UNK record_character_animation_status_event();
M2C_UNK reset_character_animation_request_state();
M2C_UNK set_character_animation_transform();
extern M2C_UNK (*D_00468460[])(u8 *);
extern M2C_UNK (*D_0046851C[])(u8 *);
extern u8 *D_00470570;

void FUN_001b2cd0(u8 *arg0)
{
  s32 *new_var3;
  f32 temp_f1;
  f32 temp_f2;
  f32 temp_f2_2;
  s8 *new_var;
  s8 *new_var2;
  int var_s2;
  s8 *new_var4;
  s32 var_v0;
  u8 *temp_s0;
  temp_f2 = *((f32 *) (((s8 *) arg0) + 0x1848));
  new_var = (s8 *) arg0;
  new_var4 = new_var + 0xCB6;
  new_var2 = (s8 *) D_00470570;
  temp_s0 = arg0 + 0x1360;
  if (!(temp_f2 < 0.0f))
  {
    if ((*((s16 *) (((s8 *) temp_s0) + 0x44))) > (0 - 1))
    {
      var_v0 = 0;
      if (!((((f32) (*((s32 *) (((s8 *) temp_s0) + 0x54)))) * (*((f32 *) (new_var2 + 0x88F0)))) < temp_f2))
      {
        var_v0 = 1;
      }
      if (var_v0 == 0)
      {
        reset_character_animation_request_state(arg0);
      }
    }
    else
    {
      if (FUN_001e91d0() == 0)
      {
        reset_character_animation_request_state(arg0);
      }
    }
  }
  temp_f2_2 = *((f32 *) (new_var + 0x1848));
  if (!(temp_f2_2 < 0.0f))
  {
    temp_f1 = (*((f32 *) (new_var + 0xCB8))) - temp_f2_2;
    *((f32 *) (new_var + 0x1850)) = temp_f1;
    if (!(temp_f1 < 50.0f))
    {
      finalize_character_animation_request(arg0);
    }
    else
    {
      var_s2 = 0;
      if ((*((s16 *) (((s8 *) temp_s0) + 0x44))) > (0 - 1))
      {
        if ((*((s32 *) (((s8 *) temp_s0) + 0x50))) == 1)
        {
          var_s2 = 1;
        }
      }
      else
      {
        if (FUN_001e9190(arg0) != 0)
        {
          var_s2 = 1;
        }
      }
      if (var_s2 != 0)
      {
        reset_character_animation_request_state(arg0);
        *((s8 *) (new_var + 0x2002)) = 1;
        *((s32 *) (new_var + 0x1864)) = 1;
        set_character_animation_transform(arg0);
        *((s8 *) (new_var + 0x2004)) = 1;
        *((s8 *) (new_var + 0x1FFB)) = 1;
        *((s16 *) (new_var + 0xCB6)) = 0;
        *((s8 *) (new_var + 0x2006)) = 0;
        D_00468460[0](arg0);
        record_character_animation_status_event(1, arg0);
        *((s32 *) (new_var + 0xCA4)) = 0x3F400000;
        *((s32 *) (new_var + 0xCA8)) = 0x3CF5C28F;
        *((s8 *) (new_var + 0x2002)) = 0;
        FUN_001abd30(arg0 + 0x1360);
        enqueue_character_animation_state_value(arg0, -3);
      }
      *((s32 *) (new_var + 0x184C)) = 0x3DCCCCCD;
    }
  }
  advance_character_frame_state_with_unit_scale(arg0, 0);
  if ((*((s32 *) (new_var + 0xC64))) != 0)
  {
    *((s8 *) (new_var + 0x2004)) = 1;
    *((s8 *) (new_var + 0x1FFB)) = 1;
    *((s16 *) (new_var + 0xCB6)) = 0;
    *((s8 *) (new_var + 0x2006)) = 0;
    D_0046851C[0](arg0);
    record_character_animation_status_event(1, arg0);
    FUN_001abd30(temp_s0);
  }
}











