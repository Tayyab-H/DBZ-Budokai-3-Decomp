#include "m2c_prelude.h"

typedef void (*OverlayTaskCallback)(u8 *);

typedef struct {
    u8 unused[0x0C];
    s32 requested;
    s32 current;
} OverlayTaskState;

extern void FUN_002c02c0(u8 *);

void FUN_002c03b0(u8 *task)
{
    OverlayTaskState *state = (OverlayTaskState *)(task + 0x30);
    s32 requested = state->requested;
    OverlayTaskCallback callback;

    if (requested == -1)
        return;

    callback = FUN_002c02c0;
    state->current = requested;
    if (callback == (OverlayTaskCallback)0)
        callback = 0;
    *(OverlayTaskCallback *)(task + 0x1C) = callback;
}
