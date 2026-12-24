#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 quad; f32 f[4]; } RenderSampleVector;
typedef struct { RenderSampleVector position; u8 opaque_tail[0x10]; } RenderPositionSample;
typedef struct { u8 red, green, blue, alpha; } RenderChannels;
typedef union { RenderChannels channels; f32 word; } RenderChannelWord;

typedef struct {
    RenderSampleVector color;
    RenderChannelWord adjustment;
    s32 blend;
} RenderColorSample;
typedef struct { f32 x, y, rotation; } RenderScaleSample;
typedef struct {
    s32 mode;
    u32 clip;
    u8 unused08[8];
    RenderSampleVector uv;
} RenderUVSample;
typedef struct {
    RenderSampleVector position, color;
    RenderChannelWord channels;
    u8 unused24[12];
    f32 position_x, position_y, rect_x, rect_y, rotation;
} RenderComposerState;
typedef struct {
    f32 angle;
    u32 flags;
    s32 blend;
    u32 clip;
    const void *resource;
    u32 resource_flags;
    s16 mode, group;
    RenderChannels channels;
    RenderSampleVector position;
    f32 x0, y0, x1, y1;
    RenderSampleVector uv, color;
} ComposedRenderRecord;

typedef char ComposerLayout[
    sizeof(ComposedRenderRecord) == 0x60 &&
    sizeof(RenderComposerState) == 0x50 &&
    sizeof(RenderPositionSample) == 0x20 &&
    offsetof(RenderColorSample, blend) == 0x14 &&
    offsetof(RenderComposerState, rect_x) == 0x38 &&
    offsetof(RenderComposerState, rotation) == 0x40 &&
    offsetof(ComposedRenderRecord, position) == 0x20 ? 1 : -1];

extern RenderComposerState *D_004706CC;
extern s32 *D_004706D0;
extern const void *D_00470704;
extern u32 D_0047070C;
extern s32 D_00470708;
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);

static inline s32 saturate_add_channel(s32 x, s32 y)
{
    s32 sum = x + y;
    if (sum < 256)
        return sum;
    return 255;
}

void compose_render_record_from_samples(ComposedRenderRecord *record,
    const RenderPositionSample *position, const RenderColorSample *color,
    const RenderScaleSample *scale, const RenderUVSample *uv)
{
    f32 sine, cosine;
    RenderPositionSample transformed;
    RenderSampleVector *out_uv = &record->uv;
    const RenderSampleVector *tex = &uv->uv;

    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(tex)
        sqc2 vf1, 0(out_uv)
    }
    record->mode = (s16)uv->mode;
    record->clip = uv->clip;
    record->blend = color->blend;
    record->resource = D_00470704;
    record->resource_flags = D_0047070C;
    record->group = (s16)D_00470708;

    if (!(*D_004706D0 & 0x20)) {
        if (1.0f != D_004706CC->rect_x) {
            record->x0 *= D_004706CC->rect_x;
            record->x1 *= D_004706CC->rect_x;
        }
        if (1.0f != D_004706CC->rect_y) {
            record->y0 *= D_004706CC->rect_y;
            record->y1 *= D_004706CC->rect_y;
        }
    }
    if (1.0f != scale->x) {
        record->x0 *= scale->x;
        { f32 x = record->x1; record->x1 = x * scale->x; }
    }
    if (1.0f != scale->y) {
        record->y0 *= scale->y;
        { f32 y = record->y1; record->y1 = y * scale->y; }
    }

    transformed = *position;
    if (!(*D_004706D0 & 0x20)) {
        f32 angle, zero;
        zero = 0.0f;
        angle = D_004706CC->rotation;
        if (angle != zero) {
            f32 tx, x, cos, y, ty, sin, z;
            lookup_phase_sine_cosine((u32)(s32)(s16)(s32)(32768.0f * angle / 180.0f), &sine, &cosine);
            x = transformed.position.f[0];
            cos = cosine;
            transformed.position.f[3] = 1.0f;
            y = transformed.position.f[1];
            sin = sine;
            z = transformed.position.f[2];
            tx = x * cos - y * sin;
            ty = x * sin + y * cos;
            transformed.position.f[0] = tx;
            transformed.position.f[2] = z;
            transformed.position.f[1] = ty;
        }
        if (1.0f != D_004706CC->position_x)
            transformed.position.f[0] *= D_004706CC->position_x;
        if (1.0f != D_004706CC->position_y)
            transformed.position.f[1] *= D_004706CC->position_y;
    }

    {
        u32 flags = *D_004706D0;
        if (!(flags & 8)) {
            if (flags & 0x40) {
                const RenderComposerState *state = D_004706CC;
                RenderSampleVector *out_position = &record->position;
                /* VU0 macro code */
                asm {
                    lqc2 vf1, 0(state)
                    sqc2 vf1, 0(out_position)
                }
            } else {
                const RenderComposerState *state = D_004706CC;
                RenderSampleVector *out_position = &record->position;
                const RenderPositionSample *input = &transformed;
                /* VU0 macro code */
                asm {
                    lqc2 vf1, 0(state)
                    lqc2 vf2, 0(input)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out_position)
                }
            }
        }
    }
    record->angle = scale->rotation + D_004706CC->rotation;
    {
        u32 flags = *D_004706D0;
        if (!(flags & 0x10)) {
            if (flags & 0x80) {
                const RenderSampleVector *state_color = &D_004706CC->color;
                RenderSampleVector *out_color = &record->color;
                const RenderChannels *ch;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(state_color)
                    sqc2 vf1, 0(out_color)
                }
                ch = &D_004706CC->channels.channels;
                record->channels.red = ch->red;
                record->channels.green = ch->green;
                record->channels.blue = ch->blue;
                record->channels.alpha = ch->alpha;
            } else {
                const RenderSampleVector *state_color = &D_004706CC->color;
                RenderSampleVector *out_color = &record->color;
                RenderChannelWord combined, base, addition;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(color)
                    lqc2 vf2, 0(state_color)
                    vmul.xyzw vf1, vf1, vf2
                    sqc2 vf1, 0(out_color)
                }
                {
                    const RenderChannels *sample_channels = &color->adjustment.channels;
                    RenderChannels *sample_copy = &addition.channels;
                    RenderChannels *state_copy = &base.channels;
                    *sample_copy = *sample_channels;
                    *state_copy = D_004706CC->channels.channels;
                }
                {
                    const s32 total = (s32)base.channels.red + (s32)addition.channels.red;
                    const s32 value = total > (256 - 1) ? 255 : total;
                    base.channels.red = (u8)value;
                }
                {
                    const s32 value = ((s32)base.channels.green + (s32)addition.channels.green) > (256 - 1) ? 255 : ((s32)base.channels.green + (s32)addition.channels.green);
                    base.channels.green = (u8)value;
                }
                {
                    const s32 total = (s32)base.channels.blue + (s32)addition.channels.blue;
                    const s32 value = total > (256 - 1) ? 255 : total;
                    base.channels.blue = (u8)value;
                }
                {
                    const s32 total = (s32)base.channels.alpha + (s32)addition.channels.alpha;
                    const s32 value = total > (256 - 1) ? 255 : total;
                    base.channels.alpha = (u8)value;
                }
                { const f32 *word = &base.word; f32 *result = &combined.word; *result = *word; }
                record->channels.red = combined.channels.red;
                record->channels.green = combined.channels.green;
                record->channels.blue = combined.channels.blue;
                record->channels.alpha = combined.channels.alpha;
            }
        } else {
            record->color.f[0] = color->color.f[0];
            record->color.f[1] = color->color.f[1];
            record->color.f[2] = color->color.f[2];
            record->color.f[3] = color->color.f[3];
            record->channels.red = color->adjustment.channels.red;
            record->channels.green = color->adjustment.channels.green;
            record->channels.blue = color->adjustment.channels.blue;
            record->channels.alpha = color->adjustment.channels.alpha;
        }
    }
}
