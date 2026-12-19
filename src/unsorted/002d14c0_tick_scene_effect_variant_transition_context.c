#include "m2c_prelude.h"
typedef struct AudioIds { s32 ids[3]; } AudioIds;
extern s32 D_00470704, D_00470708, D_0047070C, D_00470238;
extern f32 D_004703BC, D_004E0618[];
extern AudioIds D_00456AF0;
void set_resource_translation_context(s32, s32);
void advance_render_animation_node(s32, f32);
void collect_render_queue_records(s32);
void apply_scene_effect_track_state(u8 *);
void flush_render_queue_records(void);
void sample_render_track_c_from_segment_chain(s32, void *, s32, f32);
void FUN_002c0470(s32, void *);
void FUN_002c0490(s32, s32);
u32 advance_pseudorandom_state(s32);
s32 request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
s32 acquire_render_record_node(s32, f32);
s32 build_render_node_from_source(s32, f32);
void tick_scene_effect_transition_context(void);
void tick_scene_effect_variant_transition_context(u8 *arg0)
{
  u8 *s0 = *((u8 **) (arg0 + 0x30));
  u8 track[0x20];
  AudioIds ids;
  s32 j;
  u8 *out;
  s32 node;
  s32 i;
  u32 variant;
  f32 f;
  s32 t;
  s8 *p;
  u32 n;
  t = *((s32 *) (s0 + 4));
  D_00470704 = t;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(t, 0x1000);
  D_00470238 = 0;
  {
  s32 nodes[6] = {0};
  nodes[0] = *((s32 *) (s0 + 8));
  nodes[1] = *((s32 *) (s0 + 0xC));
  nodes[2] = *((s32 *) (s0 + 0x10));
  nodes[3] = *((s32 *) (s0 + 0x14));
  nodes[4] = *((s32 *) (s0 + 0x24));
  nodes[5] = *((s32 *) (s0 + 0x2C));
  t = *((s32 *) (s0 + 4));
  D_00470704 = t;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(t, 0x1000);
  D_00470238 = 0;
  for (i = 0; i < 6; i++)
  {
    node = nodes[i];
    if (node)
    {
      advance_render_animation_node(node, 1.0f);
      collect_render_queue_records(node);
    }
  }

  if ((*((u8 *) (s0 + 0x37))) >= 3)
  {
    apply_scene_effect_track_state(s0);
  }
  }
  flush_render_queue_records();
  f = (*((f32 *) (s0 + 0x3C))) - D_004703BC;
  *((f32 *) (s0 + 0x3C)) = f;
  if (f <= 0.0f)
  {
    sample_render_track_c_from_segment_chain(*((s32 *) ((*((u8 **) ((*((u8 **) s0)) + 0x1C))) + 0x4C)), track, -1, 0.0f);
    FUN_002c0470(*((s32 *) (s0 + 0x30)), track);
    variant = advance_pseudorandom_state(0x20) % 3U;
    *((u8 *) (s0 + 0x39)) = variant;
    FUN_002c0490(*((s32 *) (s0 + 0x30)), *((u8 *) (s0 + 0x39)));
    ids = D_00456AF0;
    *((s32 *) (s0 + 0x40)) = request_audio_resource_on_route(1, ((s32 *) (&ids))[variant] | 0x20000, 0);
    set_audio_route_gain(*((s32 *) (s0 + 0x40)), D_004E0618[0]);
    set_audio_route_state(*((s32 *) (s0 + 0x40)), 0);
    *((f32 *) (s0 + 0x3C)) = 10.0f;
    *((u8 *) (s0 + 0x37)) = 3;
    t = *((s32 *) (s0 + 4));
    D_00470704 = t;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(t, 0x1000);
    D_00470238 = 0;
    j = 0;
    out = s0;
    do
    {
      *((s32 *) (out + 0x18)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) s0)) + 0x1C))) + ((j + 0x1E) * 4))), 0.0f);
      j++;
      out += 4;
    }
    while (j < 3);
    *((s32 *) (s0 + 0x24)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) s0)) + 0x14))) + 0x18)), 0.0f);
    *((s32 *) (s0 + 0x28)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) s0)) + 0x14))) + 0x20)), 0.0f);
    *((void **) (arg0 + 0x1C)) = (tick_scene_effect_transition_context == 0) ? (0) : ((void *) tick_scene_effect_transition_context);
  }
}

