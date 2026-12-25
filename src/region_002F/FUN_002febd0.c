#include "m2c_prelude.h"

typedef union StripVector {
    u128 quad;
    f32 values[4];
} StripVector;

typedef struct { f32 x, y; } ResultsViewport;
typedef struct ResultsMenuView {
    u8 pad00[0x30];
    ResultsViewport viewport;
} ResultsMenuView;

typedef struct ResultsStateView {
    u8 pad00[0x40];
    ResultsMenuView *menu;
} ResultsStateView;

extern ResultsStateView *D_00470974;
extern const StripVector D_00458BF0;
extern void FUN_00136870(s32, s32, const f32 *, s32, s32, s32);
extern void append_vu_transform_packet(const f32 *);
extern void flush_render_packet_batch(void);

void FUN_002febd0(f32 left, f32 right, f32 row)
{
    StripVector point, color;

    if (row < -5.0f || !(row <= 605.0f))
        return;
    if (!(left <= right)) {
        f32 temp = right;
        right = left;
        left = temp;
    }
    if (right < -5.0f || !(left <= 805.0f))
        return;
    {
        f32 *vector = point.values;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(vector)
        }
    }
    point.values[1] = row - 2.5f;
    point.values[0] = left - 2.5f;
    color = D_00458BF0;
    { const ResultsViewport *viewport = &D_00470974->menu->viewport; color.values[3] = viewport->y; }
    FUN_00136870(1, 0x910, color.values, -1, 0x44, 0);
    append_vu_transform_packet(point.values);
    point.values[1] += 5.0f;
    append_vu_transform_packet(point.values);
    point.values[0] = 2.5f + right;
    point.values[1] -= 5.0f;
    append_vu_transform_packet(point.values);
    point.values[1] += 5.0f;
    append_vu_transform_packet(point.values);
    flush_render_packet_batch();
    return;
}
