#include "m2c_prelude.h"

typedef struct RenderTrackKey {
    s16 frame;
    s16 mode;
} RenderTrackKey;

typedef struct RenderTrackSampleA {
    f32 x, y, z;
    f32 xy_curve, z_curve;
    struct { f32 a,b,c; } extra;
} RenderTrackSampleA;

typedef struct RenderTrackA {
    u32 flags;
    s16 count;
    s16 duration;
    u32 unknown_08[2];
    RenderTrackKey *keys;
    RenderTrackSampleA *samples;
} RenderTrackA;

static s32 find_render_track_key_index(u8 *arg0, s32 arg1, s32 arg2, f32 fparg0)
{
  s32 key;
  s32 temp_v1;
  s32 var_a2;
  s32 var_v1;
  u8 *temp_a1;
  var_a2 = arg2;
  if (fparg0 < 1.0f)
  {
    return 0;
  }
  key = (s32) fparg0;
  if (var_a2 == (-1))
  {
    temp_v1 = ((s32) (arg1 + 1)) >> 1;
    var_v1 = temp_v1;
    var_a2 = arg1 >> 1;
    if (var_v1 > (2 - 1))
    {
      do
      {
        if ((*((s16 *) (arg0 + (var_a2 * 4)))) <= key)
        {
          var_a2 += var_v1 >> 1;
        }
        else
        {
          var_a2 -= var_v1 >> 1;
        }
        var_v1 = ((s32) (var_v1 + 1)) >> 1;
      }
      while (var_v1 >= 2);
    }
    if ((*((s16 *) (arg0 + (var_a2 * 4)))) > key)
    {
      var_a2 -= 1;
    }
  }
  else
  {
    temp_v1 = arg1 - 1;
    loop_13:
    temp_a1 = arg0 + (var_a2 * 4);

    if ((*((s16 *) (((s8 *) temp_a1) + 0))) <= key)
    {
      if ((*((s16 *) (((s8 *) temp_a1) + 4))) <= key)
      {
        var_a2 += 1;
        goto block_17;
      }
    }
    else
    {
      var_a2 -= 1;
      block_17:
      if (var_a2 <= 0)
      {
        var_a2 = 0;
      }
      else
      {
        if (var_a2 >= temp_v1)
        {
          var_a2 = temp_v1;
        }
        else
        {
          goto loop_13;
        }
      }

    }
  }
  return var_a2;
}


static inline f32 normalize_track_a_time(RenderTrackA *track, f32 time)
{
    s32 frame;
    if (track == 0 || track->keys == 0)
        return 0.0f;
    if (track->flags & 1) {
        frame = (s32)time;
        return (f32)(frame % track->duration) + (time - (f32)frame);
    }
    if (!(time < (f32)track->duration))
        return (f32)track->duration;
    return time;
}

#define COPY_A(dst,src) do { \
    const RenderTrackSampleA *from = (src); \
    (dst)->x = from->x; \
    (dst)->y = from->y; \
    (dst)->z = from->z; \
    (dst)->xy_curve = from->xy_curve; \
    (dst)->z_curve = from->z_curve; \
    (dst)->extra = from->extra; \
} while (0)

#define BLEND_A(dst,src,next,t) do { \
    const RenderTrackSampleA *from = (src), *to = (next); \
    f32 fraction = (t); \
    f32 curve = from->xy_curve; \
    f32 weight = fraction * curve + (1.0f - curve) * (fraction * fraction); \
    f32 square = fraction * fraction; \
    f32 remaining = 1.0f - weight; \
    (dst)->x = remaining * from->x + weight * to->x; \
    (dst)->y = remaining * from->y + weight * to->y; \
    curve = from->z_curve; \
    weight = fraction * curve + (1.0f - curve) * square; \
    remaining = 1.0f - weight; \
    (dst)->z = remaining * from->z + weight * to->z; \
} while (0)

void sample_render_track_a(RenderTrackA *track, RenderTrackSampleA *output, s32 index, f32 time)
{
    RenderTrackSampleA *sample;
    RenderTrackSampleA *samples;
    RenderTrackKey *key;
    s16 start;
    s16 end;
    f32 elapsed;
    const f32 epsilon = 0.00001f;

    if (track != 0 && track->keys != 0) {
        time = normalize_track_a_time(track, time);
        if (index < 0) {
            if (time == (f32)track->duration) {
                index = track->count - 1;
            } else {
                index = find_render_track_key_index((u8 *)track->keys, track->count, -1, time);
            }
        }
        key = track->keys + index;
        samples = track->samples;
        sample = samples + index;
        switch (key->mode) {
        case 0:
            COPY_A(output, sample);
            break;
        case 1:
            start = key->frame;
            elapsed = time - (f32)start;
            if (elapsed < epsilon) {
                COPY_A(output, sample);
            } else if (index == track->count - 1) {
                if ((track->flags & 1) != 0) {
                    end = track->duration;
                    if ((f32)end - time < epsilon) {
                        COPY_A(output, samples);
                    } else {
                        BLEND_A(output, sample, samples, elapsed / (f32)(end - start));
                    }
                } else {
                    COPY_A(output, sample);
                }
            } else {
                end = key[1].frame;
                if ((f32)end - time < epsilon) {
                    COPY_A(output, sample + 1);
                } else {
                    BLEND_A(output, sample, sample + 1, elapsed / (f32)(end - start));
                }
            }
            break;
        case 2:
        case 3:
            break;
        }
    } else {
        output->x = 1.0f;
        output->y = 1.0f;
        output->z = 0.0f;
    }
}
