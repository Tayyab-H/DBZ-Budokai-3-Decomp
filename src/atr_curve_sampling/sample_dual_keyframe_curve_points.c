#include "m2c_prelude.h"
#include <stddef.h>

typedef union {
    u128 alignment;
    f32 lane[4];
    u32 word[4];
} AtrCurveVector;

typedef struct {
    AtrCurveVector knot;
    AtrCurveVector component[6];
} AtrDualCurveInput;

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
extern f32 FUN_002c60b0(void *, f32);

#define LOAD_ATR_COLUMN(spline, input, column) do { \
    memcpy_00125740(&(spline).knot, &(input)->knot, sizeof(AtrCurveVector)); \
    memcpy_00125740(&(spline).value, &(input)->component[column], sizeof(AtrCurveVector)); \
    (spline).flags = 0x200; \
    build_natural_cubic_spline_coefficients(&(spline)); \
} while (0)

s32 sample_dual_keyframe_curve_points(f32 distance, f32 start, f32 span,
                                     AtrCurveVector *first, AtrCurveVector *second,
                                     const AtrDualCurveInput *input)
{
    AtrCubicSpline spline_first;
    AtrCubicSpline spline_second;
    s32 count = 0;
     if (!(distance <= 10.0f)) {
        f32 time1;
        f32 time2;
        f32 time3;
        f32 time4;
        count = 4;
        time1 = 0.2f * span + start;
        time2 = 0.4f * span + start;
        time3 = 0.6f * span + start;
        time4 = 0.8f * span + start;
        LOAD_ATR_COLUMN(spline_first, input, 0);
        first[0].lane[0] = FUN_002c60b0(&spline_first, time1);
        first[1].lane[0] = FUN_002c60b0(&spline_first, time2);
        first[2].lane[0] = FUN_002c60b0(&spline_first, time3);
        first[3].lane[0] = FUN_002c60b0(&spline_first, time4);
        LOAD_ATR_COLUMN(spline_first, input, 1);
        first[0].lane[1] = FUN_002c60b0(&spline_first, time1);
        first[1].lane[1] = FUN_002c60b0(&spline_first, time2);
        first[2].lane[1] = FUN_002c60b0(&spline_first, time3);
        first[3].lane[1] = FUN_002c60b0(&spline_first, time4);
        LOAD_ATR_COLUMN(spline_first, input, 2);
        first[0].lane[2] = FUN_002c60b0(&spline_first, time1);
        first[1].lane[2] = FUN_002c60b0(&spline_first, time2);
        first[2].lane[2] = FUN_002c60b0(&spline_first, time3);
        first[3].lane[2] = FUN_002c60b0(&spline_first, time4);
        first[0].lane[3] = 1.0f;
        first[1].lane[3] = 1.0f;
        first[2].lane[3] = 1.0f;
        first[3].lane[3] = 1.0f;
        LOAD_ATR_COLUMN(spline_second, input, 3);
        second[0].lane[0] = FUN_002c60b0(&spline_second, time1);
        second[1].lane[0] = FUN_002c60b0(&spline_second, time2);
        second[2].lane[0] = FUN_002c60b0(&spline_second, time3);
        second[3].lane[0] = FUN_002c60b0(&spline_second, time4);
        LOAD_ATR_COLUMN(spline_second, input, 4);
        second[0].lane[1] = FUN_002c60b0(&spline_second, time1);
        second[1].lane[1] = FUN_002c60b0(&spline_second, time2);
        second[2].lane[1] = FUN_002c60b0(&spline_second, time3);
        second[3].lane[1] = FUN_002c60b0(&spline_second, time4);
        LOAD_ATR_COLUMN(spline_second, input, 5);
        second[0].lane[2] = FUN_002c60b0(&spline_second, time1);
        second[1].lane[2] = FUN_002c60b0(&spline_second, time2);
        second[2].lane[2] = FUN_002c60b0(&spline_second, time3);
        second[3].lane[2] = FUN_002c60b0(&spline_second, time4);
        second[0].lane[3] = 1.0f;
        second[1].lane[3] = 1.0f;
        second[2].lane[3] = 1.0f;
        second[3].lane[3] = 1.0f;
    } else if (distance <= 10.0f && !(distance <= 6.0f)) {
        f32 time1;
        f32 time2;
        f32 time3;
        count = 3;
        time1 = 0.25f * span + start;
        time2 = 0.5f * span + start;
        time3 = 0.75f * span + start;
        LOAD_ATR_COLUMN(spline_first, input, 0);
        first[0].lane[0] = FUN_002c60b0(&spline_first, time1);
        first[1].lane[0] = FUN_002c60b0(&spline_first, time2);
        first[2].lane[0] = FUN_002c60b0(&spline_first, time3);
        LOAD_ATR_COLUMN(spline_first, input, 1);
        first[0].lane[1] = FUN_002c60b0(&spline_first, time1);
        first[1].lane[1] = FUN_002c60b0(&spline_first, time2);
        first[2].lane[1] = FUN_002c60b0(&spline_first, time3);
        LOAD_ATR_COLUMN(spline_first, input, 2);
        first[0].lane[2] = FUN_002c60b0(&spline_first, time1);
        first[1].lane[2] = FUN_002c60b0(&spline_first, time2);
        first[2].lane[2] = FUN_002c60b0(&spline_first, time3);
        first[0].lane[3] = 1.0f;
        first[1].lane[3] = 1.0f;
        first[2].lane[3] = 1.0f;
        LOAD_ATR_COLUMN(spline_second, input, 3);
        second[0].lane[0] = FUN_002c60b0(&spline_second, time1);
        second[1].lane[0] = FUN_002c60b0(&spline_second, time2);
        second[2].lane[0] = FUN_002c60b0(&spline_second, time3);
        LOAD_ATR_COLUMN(spline_second, input, 4);
        second[0].lane[1] = FUN_002c60b0(&spline_second, time1);
        second[1].lane[1] = FUN_002c60b0(&spline_second, time2);
        second[2].lane[1] = FUN_002c60b0(&spline_second, time3);
        LOAD_ATR_COLUMN(spline_second, input, 5);
        second[0].lane[2] = FUN_002c60b0(&spline_second, time1);
        second[1].lane[2] = FUN_002c60b0(&spline_second, time2);
        second[2].lane[2] = FUN_002c60b0(&spline_second, time3);
        second[0].lane[3] = 1.0f;
        second[1].lane[3] = 1.0f;
        second[2].lane[3] = 1.0f;
    } else if (distance <= 6.0f && !(distance <= 2.0f)) {
        f32 time1;
        f32 time2;
        count = 2;
        time1 = 0.33f * span + start;
        time2 = 0.67f * span + start;
        LOAD_ATR_COLUMN(spline_first, input, 0);
        first[0].lane[0] = FUN_002c60b0(&spline_first, time1);
        first[1].lane[0] = FUN_002c60b0(&spline_first, time2);
        LOAD_ATR_COLUMN(spline_first, input, 1);
        first[0].lane[1] = FUN_002c60b0(&spline_first, time1);
        first[1].lane[1] = FUN_002c60b0(&spline_first, time2);
        LOAD_ATR_COLUMN(spline_first, input, 2);
        first[0].lane[2] = FUN_002c60b0(&spline_first, time1);
        first[1].lane[2] = FUN_002c60b0(&spline_first, time2);
        first[0].lane[3] = 1.0f;
        first[1].lane[3] = 1.0f;
        LOAD_ATR_COLUMN(spline_second, input, 3);
        second[0].lane[0] = FUN_002c60b0(&spline_second, time1);
        second[1].lane[0] = FUN_002c60b0(&spline_second, time2);
        LOAD_ATR_COLUMN(spline_second, input, 4);
        second[0].lane[1] = FUN_002c60b0(&spline_second, time1);
        second[1].lane[1] = FUN_002c60b0(&spline_second, time2);
        LOAD_ATR_COLUMN(spline_second, input, 5);
        second[0].lane[2] = FUN_002c60b0(&spline_second, time1);
        second[1].lane[2] = FUN_002c60b0(&spline_second, time2);
        second[0].lane[3] = 1.0f;
        second[1].lane[3] = 1.0f;
    } else if (distance <= 2.0f && !(distance <= 0.5f)) {
        f32 time1;
        count = 1;
        time1 = 0.5f * span + start;
        LOAD_ATR_COLUMN(spline_first, input, 0);
        first[0].lane[0] = FUN_002c60b0(&spline_first, time1);
        LOAD_ATR_COLUMN(spline_first, input, 1);
        first[0].lane[1] = FUN_002c60b0(&spline_first, time1);
        LOAD_ATR_COLUMN(spline_first, input, 2);
        first[0].lane[2] = FUN_002c60b0(&spline_first, time1);
        first[0].lane[3] = 1.0f;
        LOAD_ATR_COLUMN(spline_second, input, 3);
        second[0].lane[0] = FUN_002c60b0(&spline_second, time1);
        LOAD_ATR_COLUMN(spline_second, input, 4);
        second[0].lane[1] = FUN_002c60b0(&spline_second, time1);
        LOAD_ATR_COLUMN(spline_second, input, 5);
        second[0].lane[2] = FUN_002c60b0(&spline_second, time1);
        second[0].lane[3] = 1.0f;
    }
    return count;
}