#include "short_time_track_search.h"
#include <stdint.h>
typedef struct ShortKey { int16_t time; int8_t value; int8_t selector; } ShortKey;
typedef struct ShortTrack { int32_t unknown; int32_t count; int32_t unknown8; ShortKey *keys; } ShortTrack;
typedef struct ShortGroup { uint8_t pad[24]; ShortTrack *tracks; } ShortGroup;
int32_t find_short_time_track_segment(float time, const void *track, int32_t cursor);
void update_short_time_track_sample_state(MotionResourceIndexState *sample_state)
{
  float time = sample_state->current_sample_time;
  int32_t packed_track = sample_state->packed_group_track_selector;
  ShortTrack *track;
  int32_t count;
  ShortKey *keys;
  int32_t index;
  ShortKey *key;
  int32_t selector;
  int32_t value;
  int32_t state_count;
  if (time != sample_state->previous_sample_time)
  {
    int32_t group = (packed_track >> 16) - 1;
    uint32_t track_index = packed_track & 0xffff;
    count = group * 4;
    sample_state->previous_sample_time = time;
    track = &(*((ShortGroup **) ((((uintptr_t) count) + ((uintptr_t) sample_state)) + 12)))->tracks[track_index];
    count = track->count;
    keys = track->keys;
    if (((float) (keys[count - 1].time - 1)) <= time)
    {
      index = count - 1;
    }
    else
    {
      index = find_short_time_track_segment(time, track, sample_state->cached_key_index);
    }
    if (index != sample_state->cached_key_index)
    {
      sample_state->cached_key_index = index;
      key = &track->keys[index];
      state_count = sample_state->group_record_count_div_6;
      selector = key->selector;
      if (selector < state_count)
      {
        selector = key->selector;
      }
      else
      {
        selector = state_count - 1;
      }
      value = key->value;
      sample_state->previous_sample_selector = (int8_t) sample_state->current_sample_selector;
      sample_state->previous_sample_value = (int8_t) sample_state->current_sample_value;
      sample_state->current_sample_selector = selector;
      sample_state->current_sample_value = value;
    }
  }
}

