#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
M2C_UNK FUN_002c0490();
M2C_UNK FUN_002c0860();
void advance_render_animation_node(s32 a, f32 b);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
s32 request_audio_resource_on_route();
void set_audio_route_gain(s32 a, f32 b);
M2C_UNK set_audio_route_state();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern f32 D_004E0618[];
extern void FUN_002c32c0();

void FUN_002c3a10(u8 *arg0)
{
  u8 *temp_s2;
  s32 temp_a0;
  s32 temp_s1;
  f32 temp_f1;
  u8 *var_v1;

  temp_s2 = *((u8 **) (arg0 + 0x30));
  temp_a0 = *((s32 *) (temp_s2 + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  D_00470238 = 0;
  temp_a0 = *((s32 *) (temp_s2 + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  D_00470238 = 0;
  temp_s1 = *((s32 *) (temp_s2 + 8));
  if (temp_s1 != 0)
  {
    advance_render_animation_node(temp_s1, 1.0f);
    collect_render_queue_records(temp_s1);
  }
  FUN_002c0860(temp_s2);
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  temp_f1 = *((f32 *) (temp_s2 + 0xC4)) - D_004703BC;
  *((f32 *) (temp_s2 + 0xC4)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((s32 *) (temp_s2 + 0xC8)) = request_audio_resource_on_route(1, 0x21123, 0);
    set_audio_route_gain(*((s32 *) (temp_s2 + 0xC8)), D_004E0618[0]);
    set_audio_route_state(*((s32 *) (temp_s2 + 0xC8)), 0);
    *((s8 *) (temp_s2 + 0xAF)) = 1;
    FUN_002c0490(*((s32 *) (temp_s2 + 0x9C)), *((u8 *) (temp_s2 + 0xAE)));
    var_v1 = (u8 *) &FUN_002c32c0;
    if (var_v1 == 0)
    {
      var_v1 = 0;
    }
    *((u8 **) (arg0 + 0x1C)) = var_v1;
  }
}
