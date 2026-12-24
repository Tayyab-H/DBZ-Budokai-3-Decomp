#include "m2c_prelude.h"

typedef struct RenderEffect {
    u32 flags;
    s16 scale_start, scale_end;
    s16 position_start, position_end;
    s16 color_start, color_end;
    u8 reserved_10[8];
    const void *scale_track;
    const void *scale_aux;
    const void *position_track;
    const void *position_aux;
    const void *color_track;
} RenderEffect;
typedef struct RenderColorChannels { u8 red, green, blue, alpha; } RenderColorChannels;
typedef union RenderColorBytes {
    RenderColorChannels c;
    f32 word;
} RenderColorBytes;
typedef union EffectColorOutput {
    s128 align;
    struct {
        f32 color[4];
        RenderColorBytes add;
        f32 extra[3];
    } s;
} EffectColorOutput;
typedef struct EffectRenderState {
    f32 x, y, z, w;
    f32 color[4];
    RenderColorBytes add;
    u8 reserved_24[12];
    f32 position_scale_x, position_scale_y, scale_x, scale_y, angle;
} EffectRenderState;
typedef union EffectVectorOutput { s128 align; f32 f[8]; } EffectVectorOutput;
typedef struct EffectScaleDelta { f32 x, y, angle; } EffectScaleDelta;

extern EffectRenderState *D_004706CC;
extern u32 *D_004706D0;
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);
extern void sample_render_effect_position(const RenderEffect *, f32 *, s32, f32);
extern void sample_render_effect_color(const RenderEffect *, EffectColorOutput *, s32, f32);
extern void sample_render_effect_scale(const RenderEffect *, f32 *, s32, f32);

static inline s32 saturating_color_sum(u8 base,u8 delta)
{
    s32 sum=base+delta;
    if (sum > 255) return 255;
    return sum;
}

static inline f32 clamp_effect_time(f32 time, s16 end)
{
    f32 limit = (f32)end;
    if (!(time < limit)) return limit;
    return time;
}

static inline s32 saturating_color_sum_other(u8 base,u8 delta) { s32 sum=delta+base; if(sum>255) return 255; return sum; }

static inline f32 clamp_scale_track_duration(const RenderEffect *effect, f32 time) { if (!(time < (f32)effect->scale_end)) return (f32)effect->scale_end; return time; }

void apply_render_effect(const RenderEffect *effect, const f32 *position,
                         const EffectColorOutput *color, const EffectScaleDelta *scale, f32 time)
{
    EffectRenderState *state = D_004706CC;
    if (!(*D_004706D0 & 1u)) {
        if ((effect->flags & 0x10u) && position) {
            f32 sine, cosine;
            f32 tx, px, cs, py, ty, sn;
            f32 angle;
            angle = state->angle;
            lookup_phase_sine_cosine((u32)(s32)(s16)(s32)(32768.0f * angle / 180.0f), &sine, &cosine);
            px = position[0];
            cs = cosine;
            py = position[1];
            sn = sine;
            tx = px * cs - py * sn;
            state->x += state->position_scale_x * tx;
            ty = px * sn + py * cs;
            state->y += state->position_scale_y * ty;
            state->z += position[2];
        } else if (effect->position_track) {
            f32 sine, cosine;
            f32 angle;
            EffectVectorOutput sampled;
            f32 t, tx, px, cs, py, ty, sn;
            if (!effect || !effect->position_track) {
                t = 0.0f;
            } else if (effect->flags & 2u) {
                s32 rem = (s32)time % effect->position_end;
                f32 fraction = time-(f32)(s32)time;
                t=(f32)rem+fraction;
            } else {
                t = clamp_effect_time(time, effect->position_end);
            }
            sample_render_effect_position(effect, sampled.f, -1, t);
            angle = D_004706CC->angle;
            lookup_phase_sine_cosine((u32)(s32)(s16)(s32)(32768.0f * angle / 180.0f), &sine, &cosine);
            px = sampled.f[0];
            cs = cosine;
            py = sampled.f[1];
            sn = sine;
            tx = px * cs - py * sn;
            state->x += state->position_scale_x * tx;
            ty = px * sn + py * cs;
            state->y += state->position_scale_y * ty;
            state->z += sampled.f[2];
        }
    }
    if (!(*D_004706D0 & 2u)) {
        RenderColorBytes direct_result, sample_result, direct_base, direct_delta, sample_base, sample_delta;
        if ((effect->flags & 0x20u) && color) {
            f32 *current_color = state->color;
            const f32 *overlay_color = color->s.color;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(current_color)
                lqc2 vf2, 0(overlay_color)
                vmul.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(current_color)
            }
            direct_delta.c = color->s.add.c;
            direct_base.c = state->add.c;
            direct_base.c.red = saturating_color_sum(direct_base.c.red, direct_delta.c.red);
            direct_base.c.green = saturating_color_sum_other(direct_delta.c.green, direct_base.c.green);
            direct_base.c.blue = saturating_color_sum_other(direct_delta.c.blue, direct_base.c.blue);
            direct_base.c.alpha = saturating_color_sum_other(direct_delta.c.alpha, direct_base.c.alpha);
            direct_result = direct_base;
            state->add.c.red = direct_result.c.red;
            state->add.c.green = direct_result.c.green;
            state->add.c.blue = direct_result.c.blue;
            state->add.c.alpha = direct_result.c.alpha;
        } else if (effect->color_track) {
            EffectColorOutput sampled;
            f32 t;
            f32 *current_color;
            f32 *overlay_color;
            if (!effect || !effect->color_track) {
                t = 0.0f;
            } else if (effect->flags & 4u) {
                s32 rem = (s32)time % effect->color_end;
                f32 fraction = time-(f32)(s32)time;
                t=(f32)rem+fraction;
            } else {
                t = clamp_effect_time(time, effect->color_end);
            }
            sample_render_effect_color(effect, &sampled, -1, t);
            current_color = state->color;
            overlay_color = sampled.s.color;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(current_color)
                lqc2 vf2, 0(overlay_color)
                vmul.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(current_color)
            }
            sample_delta.c = sampled.s.add.c;
            sample_base.c = state->add.c;
            sample_base.c.red = saturating_color_sum(sample_base.c.red, sample_delta.c.red);
            sample_base.c.green = saturating_color_sum_other(sample_delta.c.green, sample_base.c.green);
            sample_base.c.blue = saturating_color_sum_other(sample_delta.c.blue, sample_base.c.blue);
            sample_base.c.alpha = saturating_color_sum_other(sample_delta.c.alpha, sample_base.c.alpha);
            sample_result = sample_base;
            state->add.c.red = sample_result.c.red;
            state->add.c.green = sample_result.c.green;
            state->add.c.blue = sample_result.c.blue;
            state->add.c.alpha = sample_result.c.alpha;
        }
    }
    if (!(*D_004706D0 & 4u)) {
        if ((effect->flags & 8u) && scale) {
            state->scale_x = scale->x * state->scale_x;
            state->scale_y = scale->y * state->scale_y;
            state->angle += scale->angle;
        } else if (effect->scale_track) {
            EffectVectorOutput sampled;
            if (!effect) {
                time = 0.0f;
            } else if (effect->flags & 1u) {
                s32 rem = (s32)time % effect->scale_end;
                f32 fraction = time-(f32)(s32)time;
                time=(f32)rem+fraction;
            } else {
                time=clamp_scale_track_duration(effect,time);
            }
            sample_render_effect_scale(effect, sampled.f, -1, time);
            state->position_scale_x *= sampled.f[0];
            state->position_scale_y *= sampled.f[1];
            state->scale_x *= sampled.f[2];
            state->scale_y *= sampled.f[3];
            state->angle += sampled.f[4];
        }
    }
}
