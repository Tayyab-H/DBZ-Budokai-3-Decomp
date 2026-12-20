#include "m2c_prelude.h"

typedef union { s128 q; f32 f[4]; } Quad;
typedef struct Point Point;
struct Point {
    Quad position;
    u8 reserved[0x20];
    f32 remaining;
    Point *earlier;
};
typedef struct {
    u8 reserved[0x48];
    f32 scale_start;
    f32 scale_end;
    u8 between[4];
    f32 quad_start;
    f32 quad_end;
    s32 lifetime;
    u8 tail[0x1C];
    s32 subdivisions;
} TrailSettings;
typedef struct {
    const TrailSettings *trail;
    u8 reserved[0x28];
    f32 fade;
} TrailState;

extern u8 *D_00470570;
extern s8 D_004703F4;
extern void FUN_00136130(const void *, const f32 *, const void *);

void FUN_002c63c0(Point *point, const TrailState *state, Quad *quad, f32 *scale)
{
    Quad payload;
    Quad position;
    Point *earlier = point->earlier;
    const TrailSettings *trail = state->trail;
    s32 i;
    s32 subdivisions;
    f32 remaining;
    f32 rate;
    f32 amount;
    u8 *settings;
    payload.f[0] = quad->f[0];
    payload.f[1] = quad->f[1];
    payload.f[2] = quad->f[2];
    subdivisions = trail->subdivisions;
    for (i = 0; i < subdivisions; subdivisions = trail->subdivisions, ++i) {
        f32 intervals = (f32)(subdivisions + 1);
        u8 *settings = D_00470570;
        f32 next_index = (f32)(i + 1);
        f32 alpha = next_index / intervals;
        f32 interpolation_rate;
        f32 lifetime_rate;
        if (settings) {
            interpolation_rate = *(f32 *)(settings + 0x88F0);
        } else {
            interpolation_rate = (D_004703F4 != 3) ? 1.0f : 1.2f;
        }
        remaining = point->remaining + ((-1.0f + alpha) * interpolation_rate);
        if (settings) {
            lifetime_rate = *(f32 *)(settings + 0x88F0);
        } else {
            lifetime_rate = (D_004703F4 != 3) ? 1.0f : 1.2f;
        }
        amount = remaining / ((f32)trail->lifetime * lifetime_rate);
        scale[0] = scale[1] = state->fade * (trail->scale_end + amount * (trail->scale_start - trail->scale_end));
        payload.f[3] = quad->f[3] = state->fade * (trail->quad_end + amount * (trail->quad_start - trail->quad_end));
        position.f[0] = point->position.f[0] - alpha * (point->position.f[0] - earlier->position.f[0]);
        position.f[1] = point->position.f[1] - alpha * (point->position.f[1] - earlier->position.f[1]);
        position.f[2] = point->position.f[2] - alpha * (point->position.f[2] - earlier->position.f[2]);
        position.f[3] = 1.0f;
        FUN_00136130(&position, scale, &payload);
    }
    settings = D_00470570;
    if (settings) {
        rate = *(f32 *)(settings + 0x88F0);
    } else {
        rate = (D_004703F4 != 3) ? 1.0f : 1.2f;
    }
    remaining = point->remaining - rate;
    point->remaining = remaining;
    settings = D_00470570;
    if (settings) {
        rate = *(f32 *)(settings + 0x88F0);
    } else {
        rate = (D_004703F4 != 3) ? 1.0f : 1.2f;
    }
    amount = remaining / ((f32)trail->lifetime * rate);
    scale[0] = scale[1] = state->fade * (trail->scale_end + amount * (trail->scale_start - trail->scale_end));
    payload.f[3] = quad->f[3] = state->fade * (trail->quad_end + amount * (trail->quad_start - trail->quad_end));
    FUN_00136130(&point->position, scale, &payload);
}
