#include "m2c_prelude.h"
#include <stddef.h>

typedef struct { s32 group, channel; f32 first_rate, second_rate; } EffectDelta;
typedef struct { s32 pad0, pad4, length, padC; } TrackKey;
typedef struct { u8 pad[0x14]; const TrackKey *keys; } TrackClip;
typedef struct {
    const void *context;
    f32 frame;
    s32 clip;
    s32 padC;
    u32 key;
    f32 rate;
    s32 enabled;
} TimelineTrack;
typedef struct {
    void *track;
    f32 frame;
    s32 pad8;
    s16 advance;
    s16 template_index;
} SampleTrack;
typedef struct {
    u8 pad[0xC];
    TimelineTrack *timeline;
    SampleTrack *sample;
} EffectDescriptor;
typedef struct {
    u8 pad0[0x10];
    EffectDescriptor *descriptor;
    u8 pad14[0x1C];
    const EffectDelta *deltas;
    u8 pad34[0x3C];
} EffectRecord;

typedef char effect_delta_size[(sizeof(EffectDelta) == 0x10) ? 1 : -1];
typedef char effect_record_descriptor[(offsetof(EffectRecord, descriptor) == 0x10) ? 1 : -1];
typedef char effect_record_deltas[(offsetof(EffectRecord, deltas) == 0x30) ? 1 : -1];
typedef char effect_descriptor_sample[(offsetof(EffectDescriptor, sample) == 0x10) ? 1 : -1];
typedef char timeline_rate_layout[(offsetof(TimelineTrack, rate) == 0x14) ? 1 : -1];
typedef char sample_template_layout[(offsetof(SampleTrack, template_index) == 0xE) ? 1 : -1];

extern f32 D_0051CD24[];
f32 FUN_002cfdd0(const void *, f32, f32);
void process_masked_effect_track_set(void *, f32 *, f32);
void store_effect_template_block_index(s32);
void update_mapped_short_track_values(const void *, u32, f32);

void FUN_001f34e0(EffectRecord *object)
{
  TimelineTrack *timeline;
  SampleTrack *sample;
  EffectDescriptor *descriptor;
  s32 selector;
  u8 *base;
  const EffectDelta *entry;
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
  entry = object->deltas;
  dt = *D_0051CD24;
  base = (u8 *)&object->deltas;
  if (entry != 0)
  {
    group = entry->group;
    mask = 0;
    do
    {
      index = entry->channel;
      if (!((mask >> index) & 1))
      {
        p = base + ((index - 6) * 4);
        x = (f32 *) (p + 0x10);
        *x = (*x) + (entry->first_rate * dt);
        *((f32 *) (p + 0x20)) = (*((f32 *) (p + 0x20))) + (entry->second_rate * dt);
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
          if (value < zero)
          {
            *x = 1.0f;
          }
        }
        value = *y;
        if (!(value <= 1.0f))
        {
          *y = zero;
        }
        else
        {
          if (value < zero)
          {
            *y = 1.0f;
          }
        }
        mask |= 1u << (entry->channel);
        if (mask == 0x3C00)
        {
          break;
        }
      }
      ++entry;
    }
    while ((entry->group) == group);
  }
    timeline = object->descriptor->timeline;
    if (timeline != 0)
    {
        dt = *D_0051CD24;
        if (!(dt < 0.0f) && timeline->enabled != 0)
        {
            selector = (s32)((((u32)timeline->clip + 1u) << 16) | timeline->key);
            update_mapped_short_track_values(timeline->context, (u32)selector, timeline->frame);
            timeline->frame = timeline->frame + timeline->rate * dt;
            if (!(timeline->frame < (f32)(*(const TrackClip *const *)(((u32)((selector >> 16) - 1) << 2) + (u32)timeline->context + 4))->keys[selector & 0xFFFF].length))
                timeline->frame = 0.0f;
        }
    }

    object = (EffectRecord *)object->descriptor;
    descriptor = (EffectDescriptor *)object;
    sample = descriptor->sample;
    if (sample != 0)
    {
        dt = *D_0051CD24;
        if (!(dt < 0.0f))
        {
            if (sample->track != 0)
            {
                SampleTrack *current;
                store_effect_template_block_index(sample->template_index);
                current = descriptor->sample;
                process_masked_effect_track_set(current->track, 0, current->frame);
                store_effect_template_block_index(0);
            }
            if (sample->advance != 0)
                sample->frame = FUN_002cfdd0(sample->track, sample->frame, dt);
        }
    }
}
