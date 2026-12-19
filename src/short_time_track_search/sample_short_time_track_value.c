#include "short_time_track_search.h"

#include <stdint.h>
#include <string.h>

typedef struct { int16_t t; int8_t v; int8_t pad; } Key;
typedef struct { int32_t a; int32_t count; int32_t b; Key *keys; } Track;
typedef struct { char pad[0x18]; Track *tracks; } Timeline;

int32_t find_short_time_track_segment(float time, const void *track,
                                      int32_t cursor);

int8_t sample_short_time_track_value(float time, const void *timeline, int32_t track_index)
{
  Track *tr = &((const Timeline *)timeline)->tracks[track_index];
  int32_t n = tr->count;
  int32_t k;
  if ((float)(tr->keys[n - 1].t - 1) <= time) {
    k = n - 1;
  } else {
    k = find_short_time_track_segment(time, tr, -1);
  }
  return tr->keys[k].v;
}
