#include "m2c_prelude.h"

s64 FUN_002c04a0();
M2C_UNK FUN_002de5a0();
M2C_UNK begin_fade_decrement();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK request_audio_resource_on_route();
void set_audio_route_gain(s32 arg0, f32 arg1);
M2C_UNK set_audio_route_state();
extern u8 *D_00470934;
extern f32 D_004E0610[];
extern void FUN_002dfe20();

void FUN_002dfec0(u8 *arg0)
{
  M2C_UNK *var_v1;
  s8 *new_var2;
  s32 var_a0;
  s8 *new_var;
  s8 *temp_s0;
  u8 *temp_s1;
  temp_s1 = D_00470934;
  if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s1) + 0)))) + 4))) != 3)
  {
    var_a0 = 0;
  }
  else
  {
    if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s1) + 4)))) + 4))) != 3)
    {
      var_a0 = 0;
    }
    else
    {
      var_a0 = 1;
    }
  }
  new_var2 = (s8 *) temp_s1;
  if ((var_a0 != 1) || ((*((s32 *) (new_var2 + 0x414))) == 0))
  {
    *((s32 *) (new_var2 + 0x414)) = (s32) ((*((s32 *) (new_var2 + 0x414))) + 1);
    return;
    *((u8 **) (new_var + 4)) = (void *) 0;
  }
  if (((((s64) (FUN_002c04a0(*((s32 *) (((s8 *) temp_s1) + 0x33C))) << 0x30)) >> 0x30) != 1) && ((((s64) (FUN_002c04a0(*((s32 *) (((s8 *) temp_s1) + 0x340))) << 0x30)) >> 0x30) != 1))
  {
    temp_s0 = D_00470934;
    *((s32 *) (((s8 *) temp_s0) + 8)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0)))) + 0x54)));
    *((s32 *) (((s8 *) temp_s0) + 0xC)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 4)))) + 0x54)));
    relocate_resource_graph(*((s32 *) (((s8 *) temp_s0) + 8)));
    *((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0)))) + 0x54)) = 0;
    new_var = (s8 *) temp_s0;
    *((s32 *) (((s8 *) (*((u8 **) (new_var + 4)))) + 0x54)) = 0;
    release_file_request(*((u8 **) (new_var + 0)), 0);
    release_file_request(*((u8 **) (new_var + 4)), 0);
    *((u8 **) (new_var + 0)) = (void *) 0;
    *((u8 **) (new_var + 4)) = (void *) 0;
    begin_fade_decrement(-1, 0);
    FUN_002de5a0();
    *((s32 *) (((s8 *) temp_s1) + 0x3A4)) = 0;
    set_audio_route_gain(0, D_004E0610[0]);
    set_audio_route_state(0, 0);
    request_audio_resource_on_route(0, 0x210AA, 0);
    var_v1 = &FUN_002dfe20;
    if ((&FUN_002dfe20) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}





