#include "m2c_prelude.h"

typedef struct { u8 red, green, blue, alpha; } TrackChannels;
typedef union {
    TrackChannels channels;
    u8 bytes[4];
    f32 packed;
} TrackColor;

typedef struct {
    f32 vector[4];
    TrackColor color;
    u32 tag;
    f32 vector_ease, color_ease;
} TrackRecord;

static inline u8 clamp_color_value(f32 value)
{
    u32 result;
    if (!(value < 255.0f)) result=255;
    else result=(u8)(u32)value;
    return (u8)result;
}

void interpolate_render_track_record(f32 fraction, void *output_pointer,
                                     const void *start_pointer, const void *end_pointer)
{
    TrackRecord *out = (TrackRecord *)output_pointer;
    const TrackRecord *start = (const TrackRecord *)start_pointer;
    const TrackRecord *end = (const TrackRecord *)end_pointer;
    f32 ease, weight, blend;
    f32 from_channel, to_channel;
    f32 eased_base, eased_linear;
    u32 fraction_bits;
    u8 red, green, blue, alpha;
    struct { TrackColor unpacked; TrackColor packed; } pipeline;

    ease = start->vector_ease;
    weight = (1.0f - ease) * (fraction * fraction) + fraction * ease;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(start)
        lqc2 vf2, 0(end)
        mfc1 fraction_bits, weight
        qmtc2 fraction_bits, vf3
        vsub.xyzw vf2, vf2, vf1
        vaddax.xyzw ACC, vf1, vf0x
        vmaddx.xyzw vf2, vf2, vf3x
        sqc2 vf2, 0(out)
    }

    eased_base = (1.0f - start->color_ease) * (fraction * fraction);
    eased_linear = fraction * start->color_ease;
    weight = eased_linear + eased_base;
    from_channel = (f32)(u8)start->color.channels.red;
    blend = (1.0f - weight) * from_channel;
    to_channel = (f32)(u32)end->color.channels.red;
    blend += weight * to_channel;
    red = clamp_color_value(blend);

    from_channel = (f32)(u32)start->color.channels.green;
    blend = (1.0f - weight) * from_channel;
    to_channel = (f32)(u32)end->color.channels.green;
    blend += weight * to_channel;
    green = clamp_color_value(blend);

    from_channel = (f32)(u32)start->color.channels.blue;
    blend = (1.0f - weight) * from_channel;
    to_channel = (f32)(u32)end->color.channels.blue;
    blend += weight * to_channel;
    blue = clamp_color_value(blend);

    from_channel = (f32)(u32)start->color.channels.alpha;
    blend = (1.0f - weight) * from_channel;
    to_channel = (f32)(u32)end->color.channels.alpha;
    blend += weight * to_channel;
    alpha = clamp_color_value(blend);

    pipeline.unpacked.channels.green = green;
    pipeline.unpacked.channels.red = red;
    pipeline.unpacked.channels.blue = blue;
    pipeline.unpacked.channels.alpha = alpha;
    pipeline.packed = pipeline.unpacked;
    out->color.channels.red = pipeline.packed.channels.red;
    out->color.channels.green = pipeline.packed.channels.green;
    out->color.channels.blue = pipeline.packed.channels.blue;
    out->color.channels.alpha = pipeline.packed.channels.alpha;
    out->tag = start->tag;
}
