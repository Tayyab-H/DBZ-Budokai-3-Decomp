#include "m2c_prelude.h"

M2C_UNK FUN_00268860();
M2C_UNK FUN_002c0470();
M2C_UNK begin_fade_decrement_with_callbacks();
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK request_audio_resource_on_route();
M2C_UNK sample_render_track_c_from_segment_chain(s32, void *, s32, float);
M2C_UNK set_audio_route_gain(s32, float);
M2C_UNK set_audio_route_state();
M2C_UNK set_render_runtime_word_00470714();
extern u8 *D_004707DC;
extern s16 D_004E05F8[];
extern f32 D_004E0610[];
extern void FUN_002693e0();

void FUN_002695b0(u8 *arg0)
{
  s32 sp40[8];
  M2C_UNK *var_v1;
  s8 *new_var3;
  s8 *temp_s0;
  s8 *new_var;
  u8 *temp_s0_2;
  f32 *fp;
  u8 *temp_s1;
  int new_var2;
  temp_s1 = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_s0 = D_004707DC;
  new_var = (s8 *) temp_s0;
  if ((*((s16 *) (((s8 *) (*((u8 **) (new_var + 4)))) + 4))) == 3)
  {
    *((s32 *) (new_var + 8)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (new_var + 0)))) + 0x54)));
    *((s32 *) (((s8 *) (*((u8 **) (new_var + 0)))) + 0x54)) = 0;
    release_file_request(*((u8 **) (((s8 *) temp_s0) + 0)), 0);
    *((s32 *) (new_var + 0)) = 0;
    *((s32 *) (new_var + 0xC)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 4)))) + 0x54)));
    *((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 4)))) + 0x54)) = 0;
    release_file_request(*((u8 **) (new_var + 4)), 0);
    new_var3 = ((s8 *) temp_s1) + 0;
    *((u8 **) (new_var + 4)) = (void *) 0;
    relocate_resource_graph(*((s32 *) (((s8 *) temp_s0) + 8)));
    dispatch_registered_resource_format(*((s32 *) (new_var + 0xC)));
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    temp_s0_2 = D_004707DC;
    if ((*D_004E05F8) != 0)
    {
      set_render_runtime_word_00470714(1);
    }
    else
    {
      set_render_runtime_word_00470714(0);
    }
    sample_render_track_c_from_segment_chain(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) (*((u8 **) (((s8 *) temp_s0_2) + 8)))) + 0x1C)))) + 0x74)), sp40, -(new_var2 = 1), 0.0f);
    FUN_002c0470(*((s32 *) (((s8 *) temp_s1) + 0x44)), sp40);
    *((s32 *) new_var3) = 0;
    fp = D_004E0610;
    FUN_00268860(temp_s1);
    *((s8 *) (((s8 *) temp_s1) + 0x51)) = new_var2;
    *((s32 *) (((s8 *) temp_s1) + 0x48)) = 0x42200000;
    set_audio_route_gain(0, *fp);
    request_audio_resource_on_route(0, 0x210A5, 0);
    set_audio_route_state(0, 0);
    var_v1 = &FUN_002693e0;
    if ((&FUN_002693e0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}



