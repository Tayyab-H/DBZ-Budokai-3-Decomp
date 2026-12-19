#include "m2c_prelude.h"
#include <stddef.h>

typedef struct ScrollEntry {
  s32 group;
  s32 layer;
  f32 x_speed;
  f32 y_speed;
} ScrollEntry;

typedef struct FrameKey {
  u8 pad[8];
  s32 frame_count;
  u32 end;
} FrameKey;

typedef struct FrameTrack {
  u8 pad[0x14];
  const FrameKey *keys;
} FrameTrack;

typedef struct TimelineResource {
  u8 pad[4];
  const FrameTrack *track[];
} TimelineResource;

typedef struct RenderResource {
  u8 pad[0x424];
  f32 frame;
  u8 until_tracks[0x44];
  const FrameTrack *track[];
} RenderResource;

typedef struct TimelineCursor {
  const TimelineResource *resource;
  f32 frame;
  s32 bank;
  u32 control;
  u32 channel;
  f32 speed;
  s32 playing;
} TimelineCursor;

typedef struct RenderCursor {
  RenderResource *resource;
  f32 frame;
  s32 bank;
  u32 control;
  u32 channel;
  f32 speed;
  s32 playing;
  f32 parameter;
} RenderCursor;

typedef struct SampleCursor {
  void *track_set;
  f32 frame;
  u32 flags;
  s16 playing;
  s16 block_index;
} SampleCursor;

typedef struct TrackBundle {
  u8 pad[8];
  RenderCursor *render;
  TimelineCursor *timeline;
  SampleCursor *sample;
} TrackBundle;

typedef struct SceneEffect {
  u8 pad[0x10];
  TrackBundle *tracks;
  u8 until_scroll[0x1c];
  const ScrollEntry *scroll;
  u8 until_scroll_offsets[0xc];
  f32 scroll_offsets[12];
  u8 end[0x40];
} SceneEffect;

typedef char EffectLayout[
  sizeof(SceneEffect)==0xb0 && offsetof(SceneEffect,scroll_offsets)==0x40 &&
  sizeof(ScrollEntry)==0x10 && sizeof(FrameKey)==0x10 &&
  sizeof(SampleCursor)==0x10 && offsetof(TrackBundle,timeline)==0xc &&
  offsetof(TrackBundle,sample)==0x10 && offsetof(SceneEffect,tracks)==0x10 &&
  offsetof(RenderResource,track)==0x46c &&
  offsetof(SceneEffect,scroll)==0x30 &&
  offsetof(SampleCursor,block_index)==0xe &&
  offsetof(TimelineCursor,playing)==0x18 &&
  offsetof(RenderCursor,parameter)==0x1c ? 1 : -1];

extern f32 D_0051CD24[];
extern void update_mapped_short_track_values(const void *,u32,f32);
extern void apply_render_parameter_pair_if_second_nonzero(u32,f32,f32);
extern void store_effect_template_block_index(u32);
extern void process_masked_effect_track_set(void *,f32 *,f32);
extern float FUN_002cfdd0(void *track_set, float frame, float delta);

void FUN_001f2cb0(void *record)
{
  SceneEffect *effect = (SceneEffect *)record;
  u8 *base;
  const ScrollEntry *entry;
  s32 group;
  u32 mask;
  u8 *p;
  f32 *x;
  f32 *y;
  f32 new_var2;
  s32 index;
  f32 dt;
  f32 value;
  f32 zero;
  TrackBundle *tracks;
  TimelineCursor *timeline;
  RenderCursor *render;
  u32 selector;

  /* The Dynamic callback owns a run of resident table entries with one group. */
  entry = effect->scroll;
  dt = *D_0051CD24;
  tracks = effect->tracks;
  base = (u8 *)effect + 0x30;
  if (entry != 0)
  {
    group = entry->group;
    mask = 0;
    do
    {
      /* Retail Dynamic table layers 6 through 9 select the local offset pair. */
      index = entry->layer;
      if (!((mask >> index) & 1))
      {
        p = base + ((index - 6) * 4);
        x = (f32 *) (p + 0x10);
        *x = (*x) + (entry->x_speed * dt);
        *((f32 *) (p + 0x20)) = (*((f32 *) (p + 0x20))) + (entry->y_speed * dt);
        new_var2 = *x;
        value = new_var2;
        y = (f32 *) (p + 0x20);
        if (!(value <= 1.0f))
        {
          zero = 0.0f;
          *x = 0.0f;
        }
        else
        {
          zero = 0.0f;
          if (value < zero) *x = 1.0f;
        }
        value = *y;
        if (!(value <= 1.0f))
          *y = zero;
        else if (value < zero)
          *y = 1.0f;
        mask |= 1u << entry->layer;
        if (mask == 0x3c00u) break;
      }
      ++entry;
    } while (entry->group == group);
  }
  timeline = tracks->timeline;
  if (timeline != 0)
  {
    f32 delta = *D_0051CD24;
    if (!(delta < 0.0f) && timeline->playing != 0)
    {
      selector = (((u32)timeline->bank + 1u) << 16) | timeline->channel;
      update_mapped_short_track_values(timeline->resource, selector, timeline->frame);
      timeline->frame += timeline->speed * delta;
      /* Keep the retail bank origin and signed limit, including unordered reset. */
      if (!(timeline->frame < (f32)(*(const FrameTrack * const *)(((u32)(((s32)selector >> 16) - 1) << 2) + (u32)timeline->resource + 4u))->keys[selector & 0xffffu].frame_count))
        timeline->frame = 0.0f;
    }
  }
  render = tracks->render;
  if (render != 0)
  {
    f32 delta = *D_0051CD24;
    if (!(delta < 0.0f) && render->playing != 0)
    {
      u32 render_selector;
      render->resource->frame = render->frame;
      apply_render_parameter_pair_if_second_nonzero((u32)render->resource, 0.0f, render->parameter);
      render->frame += render->speed * delta;
      render_selector = (((u32)render->bank + 1u) << 16) | render->channel;
      if (!(render->frame < (f32)(*(const FrameTrack * const *)(((u32)(((s32)render_selector >> 16) - 1) << 2) + (u32)render->resource + 0x46cu))->keys[render_selector & 0xffffu].frame_count))
        render->frame = 0.0f;
    }
  }
  {
    TrackBundle *bundle = effect->tracks;
    SampleCursor *current = bundle->sample;
    if (current != 0)
    {
      f32 delta = *D_0051CD24;
      if (!(delta < 0.0f))
      {
        if (current->track_set != 0)
        {
          store_effect_template_block_index(current->block_index);
          process_masked_effect_track_set(bundle->sample->track_set, 0, bundle->sample->frame);
          store_effect_template_block_index(0);
        }
        if (current->playing != 0)
          current->frame = FUN_002cfdd0(current->track_set, current->frame, delta);
      }
    }
  }
}
