#include "m2c_prelude.h"
#include <stddef.h>
typedef struct { s16 frame, mode; } RenderTrackKey;
typedef struct { f32 r,g,b,a; } ColorQuad;
typedef struct { u8 r,g,b,a; } ColorTint;
typedef struct {
    ColorQuad rgba;
    ColorTint tint;
    u32 tag;
    f32 factor0, factor1;
} RenderColorSample;
typedef struct {
    u32 flags;
    u8 unknown04[8];
    s16 count,duration;
    u8 unknown10[0x18];
    RenderTrackKey *keys;
    RenderColorSample *samples;
} RenderColorTrack;
typedef union { f32 value; u8 channel[4]; } PackedColor;
typedef char ColorSampleExtent[(sizeof(RenderColorSample)==0x20 && offsetof(RenderColorSample,tag)==0x14) ? 1 : -1];
typedef char ColorKeysExtent[(offsetof(RenderColorTrack,keys)==0x28 && offsetof(RenderColorTrack,samples)==0x2C && offsetof(RenderColorTrack,duration)==0xE) ? 1 : -1];
extern void interpolate_render_track_record(RenderColorSample *, const RenderColorSample *, const RenderColorSample *, f32);
extern void *memcpy_00125740(void *, const void *, u32);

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


static inline f32 normalize_color_track_time(RenderColorTrack *track, f32 time)
{
    s32 frame;
    if (track == 0 || track->keys == 0)
        return 0.0f;
    if (track->flags & 4) {
        frame = (s32)time;
        return (f32)(frame % track->duration) + (time - (f32)frame);
    }
    if (!(time < (f32)track->duration))
        return (f32)track->duration;
    return time;
}

#define COPY_COLOR(dst,src) do { \
    const RenderColorSample *from = (src); \
    (dst)->rgba = from->rgba; \
    (dst)->tint = from->tint; \
    (dst)->tag = from->tag; \
    (dst)->factor0 = from->factor0; \
    (dst)->factor1 = from->factor1; \
} while (0)

void sample_render_effect_color(RenderColorTrack *track, RenderColorSample *output, s32 index, f32 time)
{
    RenderColorSample *sample;
    RenderColorSample *samples;
    RenderTrackKey *key;
    s16 start;
    s16 end;
    f32 elapsed;
    const f32 epsilon = 0.00001f;

    if (track != 0 && track->keys != 0) {
        time = normalize_color_track_time(track, time);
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
            COPY_COLOR(output, sample);
            break;
        case 1:
            start = key->frame;
            elapsed = time - (f32)start;
            if (elapsed < epsilon) {
                COPY_COLOR(output, sample);
            } else if (index == track->count - 1) {
                if ((track->flags & 4) != 0) {
                    end = track->duration;
                    if ((f32)end - time < epsilon) {
                        COPY_COLOR(output, samples);
                    } else {
                        interpolate_render_track_record(output, sample, samples, elapsed / (f32)(end - start));
                    }
                } else {
                    COPY_COLOR(output, sample);
                }
            } else {
                end = key[1].frame;
                if ((f32)end - time < epsilon) {
                    COPY_COLOR(output, sample + 1);
                } else {
                    interpolate_render_track_record(output, sample, sample + 1, elapsed / (f32)(end - start));
                }
            }
            break;
        case 2:
        case 3:
            break;
        }
    } else {
        PackedColor tint; u32 zero; PackedColor packed;
        output->rgba.a = 1.0f; output->rgba.b = 1.0f; output->rgba.g = 1.0f; output->rgba.r = 1.0f;
        zero = 0;
        memcpy_00125740(&packed,&zero,sizeof(packed));
        tint = packed;
        output->tint.r=tint.channel[0]; output->tint.g=tint.channel[1]; output->tint.b=tint.channel[2]; output->tint.a=tint.channel[3];
        output->tag=1;
    }
}
