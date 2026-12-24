#include "m2c_prelude.h"

typedef struct RenderTrackKey {
    s16 frame;
    s16 mode;
} RenderTrackKey;

typedef struct RenderScaleSample {
    f32 value0, value1, value2, value3, value4;
    f32 curve01, curve23, curve4;
} RenderScaleSample;

typedef struct RenderScaleTrack {
    u32 flags;
    s16 count;
    s16 duration;
    u32 unknown_08[4];
    RenderTrackKey *keys;
    RenderScaleSample *samples;
} RenderScaleTrack;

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


static inline f32 normalize_scale_track_time(RenderScaleTrack *track, f32 time)
{
    s32 frame;
    if (track == 0)
        return 0.0f;
    if (track->flags & 1) {
        frame = (s32)time;
        return (f32)(frame % track->duration) + (time - (f32)frame);
    }
    if (!(time < (f32)track->duration))
        return (f32)track->duration;
    return time;
}

#define COPY_SCALE(dst,src) do { \
    const RenderScaleSample *from = (src); \
    (dst)->value0 = from->value0; \
    (dst)->value1 = from->value1; \
    (dst)->value2 = from->value2; \
    (dst)->value3 = from->value3; \
    (dst)->value4 = from->value4; \
    (dst)->curve01 = from->curve01; \
    (dst)->curve23 = from->curve23; \
    (dst)->curve4 = from->curve4; \
} while (0)

#define BLEND_SCALE(dst,src,next,t) do { \
    const RenderScaleSample *from = (src), *to = (next); \
    f32 fraction = (t); \
    f32 curve = from->curve01; \
    f32 square = fraction * fraction; \
    f32 weight = fraction * curve + (1.0f - curve) * square; \
    f32 remain23, weight23; \
    f32 remaining = 1.0f - weight; \
    (dst)->value0 = remaining * from->value0 + weight * to->value0; \
    (dst)->value1 = remaining * from->value1 + weight * to->value1; \
    curve = from->curve23; \
    weight23 = fraction * curve + (1.0f - curve) * square; \
    remain23 = 1.0f - weight23; \
    (dst)->value2 = remain23 * from->value2 + weight23 * to->value2; \
    (dst)->value3 = remain23 * from->value3 + weight23 * to->value3; \
    curve = from->curve4; \
    weight = fraction * curve + (1.0f - curve) * square; \
    remaining = 1.0f - weight; \
    (dst)->value4 = remaining * from->value4 + weight * to->value4; \
} while (0)

void sample_render_effect_scale(RenderScaleTrack *track, RenderScaleSample *output, s32 index, f32 time)
{
    RenderScaleSample *sample;
    RenderScaleSample *samples;
    RenderTrackKey *key;
    s16 start;
    s16 end;
    f32 elapsed;
    const f32 epsilon = 0.00001f;

    if (track != 0 && track->keys != 0) {
        time = normalize_scale_track_time(track, time);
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
            COPY_SCALE(output, sample);
            break;
        case 1:
            start = key->frame;
            elapsed = time - (f32)start;
            if (elapsed < epsilon) {
                COPY_SCALE(output, sample);
            } else if (index == track->count - 1) {
                if ((track->flags & 1) != 0) {
                    end = track->duration;
                    if ((f32)end - time < epsilon) {
                        COPY_SCALE(output, samples);
                    } else {
                        BLEND_SCALE(output, sample, samples, elapsed / (f32)(end - start));
                    }
                } else {
                    COPY_SCALE(output, sample);
                }
            } else {
                end = key[1].frame;
                if ((f32)end - time < epsilon) {
                    COPY_SCALE(output, sample + 1);
                } else {
                    BLEND_SCALE(output, sample, sample + 1, elapsed / (f32)(end - start));
                }
            }
            break;
        case 2:
        case 3:
            break;
        }
    } else {
        output->value0 = 1.0f;
        output->value1 = 1.0f;
        output->value2 = 1.0f;
        output->value3 = 1.0f;
        output->value4 = 0.0f;
    }
}
