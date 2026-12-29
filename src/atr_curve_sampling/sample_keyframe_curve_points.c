#include "m2c_prelude.h"
#include <stddef.h>

typedef union {
    u128 alignment;
    f32 lane[4];
    u32 word[4];
} AtrCurveVector;

typedef struct {
    AtrCurveVector knot;
    AtrCurveVector component[3];
} AtrCurveInput;

typedef struct {
    AtrCurveVector knot;
    AtrCurveVector value;
    AtrCurveVector linear;
    AtrCurveVector quadratic;
    AtrCurveVector cubic;
    u32 flags;
} AtrCubicSpline;

typedef char AtrCurveSplineLength[(sizeof(AtrCubicSpline) == 0x60) ? 1 : -1];
typedef char AtrCurveFlagOffset[(offsetof(AtrCubicSpline, flags) == 0x50) ? 1 : -1];

extern void *memcpy_00125740(void *, const void *, u32);
extern void build_natural_cubic_spline_coefficients(AtrCubicSpline *);

#define LOAD_ATR_COLUMN(spline, input, column) do { \
    memcpy_00125740(&(spline).knot, &(input)->knot, sizeof(AtrCurveVector)); \
    memcpy_00125740(&(spline).value, &(input)->component[column], sizeof(AtrCurveVector)); \
    *flags = 0x200; \
    build_natural_cubic_spline_coefficients(&(spline)); \
} while (0)

#define LOAD_INITIAL_ATR_COLUMN(spline, input, column) do { \
    memcpy_00125740(&(spline).knot, &(input)->knot, sizeof(AtrCurveVector)); \
    memcpy_00125740(&(spline).value, &(input)->component[column], sizeof(AtrCurveVector)); \
    flags = &(spline).flags; \
    *flags = 0x200; \
    build_natural_cubic_spline_coefficients(&(spline)); \
} while (0)

static inline f32 evaluate_atr_spline(AtrCubicSpline *spline, u32 *flags, f32 time)
{
    s32 lo;
    s32 hi;
    s32 mid;
    f32 d;

    if ((*flags & 0x100) == 0)
        build_natural_cubic_spline_coefficients(spline);
    lo = 0;
    hi = 3;
    do {
        mid = (lo + hi) / 2;
        if (spline->knot.lane[mid] < time)
            lo = mid + 1;
        else
            hi = mid;
    } while (lo < hi);
    if (lo > 0)
        --lo;

    d = time - spline->knot.lane[lo];
    return spline->value.lane[lo] + spline->linear.lane[lo] * d
         + d * (spline->quadratic.lane[lo] * d)
         + d * (d * (spline->cubic.lane[lo] * d));
}

s32 sample_keyframe_curve_points(f32 distance, f32 start, f32 span,
                                AtrCurveVector *output, const AtrCurveInput *input)
{
    AtrCubicSpline spline;
    u32 *flags;
    s32 count = 0;
    if (!(distance <= 6.0f)) {
        f32 time1;
        f32 time2;
        f32 time3;
        count = 3;
        time1 = 0.25f * span + start;
        time2 = 0.5f * span + start;
        time3 = 0.75f * span + start;
        LOAD_INITIAL_ATR_COLUMN(spline, input, 0);
        output[0].lane[0] = evaluate_atr_spline(&spline, flags, time1);
        output[1].lane[0] = evaluate_atr_spline(&spline, flags, time2);
        output[2].lane[0] = evaluate_atr_spline(&spline, flags, time3);
        LOAD_ATR_COLUMN(spline, input, 1);
        output[0].lane[1] = evaluate_atr_spline(&spline, flags, time1);
        output[1].lane[1] = evaluate_atr_spline(&spline, flags, time2);
        output[2].lane[1] = evaluate_atr_spline(&spline, flags, time3);
        LOAD_ATR_COLUMN(spline, input, 2);
        output[0].lane[2] = evaluate_atr_spline(&spline, &spline.flags, time1);
        output[1].lane[2] = evaluate_atr_spline(&spline, &spline.flags, time2);
        output[2].lane[2] = evaluate_atr_spline(&spline, &spline.flags, time3);
        output[0].lane[3] = 1.0f;
        output[1].lane[3] = 1.0f;
        output[2].lane[3] = 1.0f;
    } else if (distance <= 6.0f && !(distance <= 2.0f)) {
        f32 time1;
        f32 time2;
        count = 2;
        time1 = 0.33f * span + start;
        time2 = 0.67f * span + start;
        LOAD_INITIAL_ATR_COLUMN(spline, input, 0);
        output[0].lane[0] = evaluate_atr_spline(&spline, flags, time1);
        output[1].lane[0] = evaluate_atr_spline(&spline, flags, time2);
        LOAD_ATR_COLUMN(spline, input, 1);
        output[0].lane[1] = evaluate_atr_spline(&spline, flags, time1);
        output[1].lane[1] = evaluate_atr_spline(&spline, flags, time2);
        LOAD_ATR_COLUMN(spline, input, 2);
        output[0].lane[2] = evaluate_atr_spline(&spline, flags, time1);
        output[1].lane[2] = evaluate_atr_spline(&spline, &spline.flags, time2);
        output[0].lane[3] = 1.0f;
        output[1].lane[3] = 1.0f;
    } else if (distance <= 2.0f && !(distance <= 0.5f)) {
        f32 time1;
        count = 1;
        time1 = 0.5f * span + start;
        LOAD_INITIAL_ATR_COLUMN(spline, input, 0);
        output[0].lane[0] = evaluate_atr_spline(&spline, flags, time1);
        LOAD_ATR_COLUMN(spline, input, 1);
        output[0].lane[1] = evaluate_atr_spline(&spline, flags, time1);
        LOAD_ATR_COLUMN(spline, input, 2);
        output[0].lane[2] = evaluate_atr_spline(&spline, &spline.flags, time1);
        output[0].lane[3] = 1.0f;
    }
    return count;
}