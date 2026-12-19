#include "m2c_prelude.h"
void FUN_00133b50(s32,s32);
void FUN_002c0470(s32,void *);
void FUN_002c0490(s32,s32);
void FUN_002c0860(void *);
u32 advance_pseudorandom_state(s32);
void advance_render_animation_node(s32,f32);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
s32 request_audio_resource_on_route(s32,s32,s32);
void sample_render_track_c_from_segment_chain(s32,void *,s32,f32); 
void set_audio_route_gain(s32,f32);
void set_audio_route_state(s32,s32);
void set_resource_translation_context(s32,s32);
typedef struct { s32 a,b; f32 c; } AudioIds;
extern AudioIds D_00456370;
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704,D_00470708,D_0047070C;
extern f32 D_004E0610[],D_004E0618[];
extern void FUN_002c32c0(u8 *);
void FUN_002c3b40(u8 *arg0)
{
  u8 *s0 = *((u8 **) (arg0 + 0x30));
  s32 s2;
  f32 f;
  u8 track[0x20];
  AudioIds ids;
  u8 *new_var;
  s32 t;
  t = *((s32 *) (s0 + 4));
  D_00470704 = t;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(t, 0x2000);
  D_00470238 = 0;
  t = *((s32 *) (s0 + 4));
  D_00470704 = t;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(t, 0x2000);
  D_00470238 = 0;
  s2 = *((s32 *) (s0 + 8));
  if (s2 != 0)
  {
    advance_render_animation_node(s2, 1.0f);
    collect_render_queue_records(s2);
  }
  FUN_002c0860(s0);
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  f = (*((f32 *) (s0 + 0xC4))) - D_004703BC;
  *((f32 *) (s0 + 0xC4)) = f;
  if (f <= 0.0f)
  {
    sample_render_track_c_from_segment_chain(*((s32 *) ((*((u8 **) ((*((u8 **) s0)) + 0x1C))) + 0x94)), track, -1, 0.0f);
    FUN_002c0470(*((s32 *) (s0 + 0x9C)), track);
    s2 = (*((u8 *)(s0 + 0xAD))) + 1;
    if (s2 >= 4)
    {
      s2 = 3;
    }
    *((u8 *) (s0 + 0xAE)) = advance_pseudorandom_state(8) % s2;
    FUN_002c0490(*((s32 *) (s0 + 0x9C)), *((u8 *) (s0 + 0xAE)));
    set_audio_route_gain(0, D_004E0610[0]);
    request_audio_resource_on_route(0, 0x210A7, 0);
    set_audio_route_state(0, 0);
    ids = D_00456370;
    *((s32 *) (s0 + 0xC8)) = request_audio_resource_on_route(1, ((s32 *) (&ids))[*((u8 *) (s0 + 0xAE))] | 0x20000, 0);
    set_audio_route_gain(*((s32 *) (s0 + 0xC8)), D_004E0618[0]);
    set_audio_route_state(*((s32 *) (s0 + 0xC8)), 0);
    *((s8 *) (s0 + 0xAF)) = 1;
    *((void (**)(u8 *))(arg0 + 0x1C)) = (FUN_002c32c0 == 0) ? 0 : FUN_002c32c0;
  }
}

