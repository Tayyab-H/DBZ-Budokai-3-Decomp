#include "m2c_prelude.h"

M2C_UNK FUN_0028df20();
M2C_UNK FUN_002e4d60();
M2C_UNK FUN_002e6770();
M2C_UNK append_render_queue_record();
M2C_UNK cleanup_audio_routes();
M2C_UNK dispatch_secondary_scene_runtime_mode();
M2C_UNK enqueue_render_graph_record();
M2C_UNK prepare_then_dispatch_scene_runtime_mode();
extern f32 D_004703BC;
extern s16 D_005C4138[];
extern s16 D_005C9F04[];

void FUN_002e5690(u8 *arg0)
{
  s8 *new_var;
  f32 temp_f2;
  u8 *temp_a0;
  u8 *temp_s0;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_f2 = (*((f32 *) (((s8 *) temp_s0) + 0x10C))) - D_004703BC;
  *((f32 *) (((s8 *) temp_s0) + 0x10C)) = temp_f2;
  if (!(temp_f2 < 0.0f))
  {
    new_var = temp_s0;
    *((f32 *) (((s8 *) new_var) + 0x2C)) = (f32) (1.0f - (temp_f2 / 60.0f));
    FUN_002e4d60(temp_s0);
    *((f32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0x28)))) + 0x5C)) = (f32) (*((f32 *) (((s8 *) temp_s0) + 0x2C)));
    append_render_queue_record(*((u8 **) (((s8 *) temp_s0) + 0x28)));
    return;
  }
  cleanup_audio_routes(1);
  new_var = (s8 *) temp_s0;
  temp_a0 = *((u8 **) (new_var + 0x28));
  if (temp_a0 != ((u8 *) 0))
  {
    enqueue_render_graph_record(temp_a0, 0);
    *((u8 **) (new_var + 0x28)) = (u8 *) 0;
  }
  *D_005C9F04 = -1;
  if ((*((u16 *) (new_var + 0xD0))) & 0x80)
  {
    FUN_0028df20();
  }
  *D_005C4138 = 1;
  FUN_002e6770(arg0);
  dispatch_secondary_scene_runtime_mode();
  prepare_then_dispatch_scene_runtime_mode();
}








