#include "m2c_prelude.h"

extern s32 FUN_0021c3d0(s32);
extern s32 FUN_0021c680(s32);
extern s32 FUN_0021c660(s32);
extern s32 FUN_0021c620(u32);
extern s32 FUN_0021c400(s32);
extern s8 D_004703F4;

typedef struct RenderProgressState {
    u32 flags;
    s32 progress;
    s32 countdown;
    s32 interval;
} RenderProgressState;

void FUN_0023e7a0(s32 selector)
{
    s32 id = FUN_0021c3d0(selector);
    const volatile s32 *render;
    volatile RenderProgressState *pending;
    const RenderProgressState *source;
    s32 limit, current;
    u32 flags;

    FUN_0021c680(id);
    render = (const volatile s32 *)(u32)FUN_0021c660(id);
    pending = (volatile RenderProgressState *)(u32)FUN_0021c620((u32)id);
    source = (const RenderProgressState *)(u32)FUN_0021c400(id);
    current = source->progress;
    limit = render[2];
    if (current < limit) {
        s32 mode = D_004703F4;
        s32 divisor = mode != 3 ? 30 : 25;
        s32 step = (s32)((u32)limit - (u32)current) / divisor;
        s32 minimum = mode != 3 ? 10 : 12;

        if (step < minimum) {
            pending->progress = (s32)((u32)current + (u32)(mode != 3 ? 10 : 12));
        } else {
            pending->progress = (s32)((u32)current + (u32)step);
        }
        limit = render[2];
        if (limit < pending->progress) {
            pending->progress = limit;
        }
    } else {
        pending->progress = limit;
    }

    flags = pending->flags;
    if ((flags & 8u) != 0) {
        if (pending->countdown > 0) {
            s32 mode = D_004703F4;
            s32 divisor = mode != 3 ? 30 : 25;
            s32 step = pending->interval / divisor;
            s32 minimum = mode != 3 ? 10 : 12;
            if (step < minimum) {
                s32 low = 10;
                switch (mode) {
                case 3: low = 12; break;
                default: break;
                }
                pending->countdown = (s32)((u32)pending->countdown - (u32)low);
            } else {
                pending->countdown = (s32)((u32)pending->countdown - (u32)step);
            }
        } else {
            pending->flags = flags ^ 8u;
            pending->interval = 0;
        }
    }
}
