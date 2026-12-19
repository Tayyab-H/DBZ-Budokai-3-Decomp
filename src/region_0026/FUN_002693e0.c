#include "m2c_prelude.h"
M2C_UNK FUN_00267e00();
M2C_UNK FUN_00268170();
M2C_UNK FUN_002c0490();
void advance_render_animation_node(s32, f32);
s32 build_render_node_from_source(s32, f32);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
s32 request_audio_resource_on_route();
void set_audio_route_gain(s32, f32);
M2C_UNK set_audio_route_state();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004707DC;
extern f32 D_004E0618[];
extern void FUN_00268e40();
void FUN_002693e0(u8 *arg0)
{
  void (*var_v1)();
  f32 temp_f1;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_s3;
  u8 *temp_s0;
  s32 temp_s5;
  s32 temp_s5_2;
  s32 var_s4;
  s32 var_s4_2;
  u8 *temp_s2;
  u8 *var_s3;
  u8 *var_s3_2;
  temp_s2 = D_004707DC;
  temp_s0 = *((u8 **) (arg0 + 0x30));
  temp_a0 = *((s32 *) (temp_s2 + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  temp_s3 = *((s32 *) (temp_s0 + 0));
  if (temp_s3 != 0)
  {
    advance_render_animation_node(temp_s3, 1.0f);
    collect_render_queue_records(temp_s3);
  }
  var_s4 = 0;
  var_s3 = temp_s0;
  do
  {
    temp_s5 = *((s32 *) (var_s3 + 0x2C));
    if (temp_s5 != 0)
    {
      advance_render_animation_node(temp_s5, 1.0f);
      collect_render_queue_records(temp_s5);
    }
    var_s4 += 1;
    var_s3 += 4;
  }
  while (var_s4 < 2);
  FUN_00268170(temp_s0);
  FUN_00267e00(temp_s0);
  var_s4_2 = 0;
  var_s3_2 = temp_s0;
  do
  {
    temp_s5_2 = *((s32 *) (var_s3_2 + 4));
    if (temp_s5_2 != 0)
    {
      advance_render_animation_node(temp_s5_2, 1.0f);
      collect_render_queue_records(temp_s5_2);
    }
    var_s4_2 += 1;
    var_s3_2 += 4;
  }
  while (var_s4_2 < 2);
  flush_render_queue_records();
  temp_f1 = (*((f32 *) (temp_s0 + 0x48))) - D_004703BC;
  *((f32 *) (temp_s0 + 0x48)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    FUN_002c0490(*((s32 *) (temp_s0 + 0x44)), 0);
    *((s32 *) (temp_s0 + 0x4C)) = request_audio_resource_on_route(1, 0x211B7, 0);
    set_audio_route_gain(*((s32 *) (temp_s0 + 0x4C)), D_004E0618[0]);
    set_audio_route_state(*((s32 *) (temp_s0 + 0x4C)), 0);
    *((s8 *) (temp_s0 + 0x50)) = 0;
    temp_a0_2 = *((s32 *) (temp_s2 + 0xC));
    D_00470704 = temp_a0_2;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0_2, 0x1000);
    D_00470238 = 0;
    *((s32 *) (temp_s0 + 0x3C)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s2 + 8))) + 0x14))) + 0x10)), 0.0f);
    var_v1 = FUN_00268e40;
    if (var_v1 == 0)
    {
      var_v1 = 0;
    }
    *((void (**)()) (arg0 + 0x1C)) = var_v1;
  }
}

