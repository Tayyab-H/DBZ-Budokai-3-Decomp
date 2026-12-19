#include "m2c_prelude.h"
void FUN_002c0490(s32, s32);
s32 advance_pseudorandom_state(s32);
void advance_render_animation_node(s32, f32);
void apply_scene_effect_track_state(void *);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
s32 get_audio_route_state(s32);
s32 request_audio_resource_on_route(s32,s32,s32,void *);
void set_audio_route_gain(s32,f32);
void set_audio_route_state(s32,s32);
void set_resource_translation_context(s32,s32);
extern s64 D_00470158;
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704,D_00470708,D_0047070C;
extern f32 D_004E0618[];
extern void tick_scene_effect_selection_state(void *);
void tick_scene_effect_transition_context(u8 *arg0)
{
  s32 audio[2];
  s64 *audio_ptr;
  u8 *ctx;
  s32 node;
  s32 i;
  s32 choice;
  s8 *clear;
  u32 new_var;
  u32 count;
  s32 *p;
  s32 resource;
  f32 time;
  void (*callback)(void *);
  ctx = *((u8 **) (arg0 + 0x30));
  resource = *((s32 *) (ctx + 4));
  D_00470704 = resource;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(resource, 0x1000);
  D_00470238 = 0;
  {
  s32 nodes[6] = {0};
  nodes[0] = *((s32 *) (ctx + 8));
  nodes[1] = *((s32 *) (ctx + 0xC));
  nodes[2] = *((s32 *) (ctx + 0x10));
  nodes[3] = *((s32 *) (ctx + 0x14));
  nodes[4] = *((s32 *) (ctx + 0x24));
  nodes[5] = *((s32 *) (ctx + 0x2C));
  resource = *((s32 *) (ctx + 4));
  D_00470704 = resource;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(resource, 0x1000);
  D_00470238 = 0;
  i = 0;
  p = nodes;
  do
  {
    node = *p;
    if (node)
    {
      advance_render_animation_node(node, 1.0f);
      collect_render_queue_records(node);
    }
    i++;
    p++;
  }
  while (i < 6);
  if (ctx[0x37] >= 3)
  {
    apply_scene_effect_track_state(ctx);
  }
  }
  flush_render_queue_records();
  if ((ctx[0x44] == 0) && (get_audio_route_state(*((s32 *) (ctx + 0x40))) == 5))
  {
    choice = advance_pseudorandom_state(0x20) & 1;
    ctx[0x3A] = choice + 7;
    FUN_002c0490(*((s32 *) (ctx + 0x30)), ctx[0x3A]);
    new_var = 0x20000;
    audio_ptr = (s64 *) audio;
    *audio_ptr = D_00470158;
    *((s32 *) (ctx + 0x40)) = request_audio_resource_on_route(1, audio[choice] | new_var, 0, audio_ptr);
    set_audio_route_gain(*((s32 *) (ctx + 0x40)), *D_004E0618);
    set_audio_route_state(*((s32 *) (ctx + 0x40)), 0);
    ctx[0x44] = 1;
  }
  time = (*((f32 *) (ctx + 0x3C))) - D_004703BC;
  *((f32 *) (ctx + 0x3C)) = time;
  if (time <= 0.0f)
  {
    *((f32 *) (ctx + 0x3C)) = 0.0f;
    ctx[0x37] = 4;
    callback = tick_scene_effect_selection_state;
    if (!tick_scene_effect_selection_state)
    {
      callback = 0;
    }
    *((void (**)(void *)) (arg0 + 0x1C)) = callback;
  }
}


