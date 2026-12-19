#include "m2c_prelude.h"

void FUN_00133b50(s32, s32);
void FUN_002c0490(s32, s32);
void FUN_002c0860(u8 *);
void advance_render_animation_node(s32, f32);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
s32 request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern f32 D_004E0618[];
extern void FUN_002c29a0();

void FUN_002c2ff0(u8 *arg0)
{
  u8 *s0 = *(u8 **)(arg0 + 0x30);
  s32 s2;
  f32 f;
  void *p;
  s32 t;
  t = *(s32 *)(s0 + 4);
  D_00470704 = t;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(t, 0x2000);
  D_00470238 = 0;
  t = *(s32 *)(s0 + 4);
  D_00470704 = t;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(t, 0x2000);
  D_00470238 = 0;
  s2 = *(s32 *)(s0 + 8);
  if (s2 != 0)
  {
    advance_render_animation_node(s2, 1.0f);
    collect_render_queue_records(s2);
  }
  FUN_002c0860(s0);
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  f = *(f32 *)(s0 + 0xC4) - D_004703BC;
  *(f32 *)(s0 + 0xC4) = f;
  if (f <= 0.0f)
  {
    *(s32 *)(s0 + 0xC8) = request_audio_resource_on_route(1, 0x2119D, 0);
    set_audio_route_gain(*(s32 *)(s0 + 0xC8), D_004E0618[0]);
    set_audio_route_state(*(s32 *)(s0 + 0xC8), 0);
    FUN_002c0490(*(s32 *)(s0 + 0x9C), 4);
    *(s8 *)(s0 + 0xAF) = 6;
    *(void **)(arg0 + 0x1C) = FUN_002c29a0 == 0 ? 0 : (void *)FUN_002c29a0;
  }
}
