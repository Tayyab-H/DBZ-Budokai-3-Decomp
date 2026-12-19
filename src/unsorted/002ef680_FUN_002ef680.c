#include "m2c_prelude.h"

typedef void (*TransitionStep)(void *);

typedef struct {
    u8 reserved_00[0x18];
    s16 phase;
    u8 reserved_1a[2];
    f32 remaining;
    u8 reserved_20[0x34];
    void *transfer;
} TransitionWork;

typedef struct {
    u8 reserved_00[0x1C];
    TransitionStep step;
    u8 reserved_20[0x10];
    TransitionWork *work;
} TransitionTask;

extern void FUN_002ee1c0(u8 *);
extern void FUN_002ecfd0(TransitionWork *, s32);
extern s16 FUN_002f24d0(void *);
extern void FUN_002f24a0(void *, void *);
extern void FUN_002f2600(void *);
extern s16 FUN_002ee7a0(TransitionWork *, void *);
extern void FUN_002ee9f0(u8 *);
extern void FUN_002edc50(TransitionWork *);
extern void FUN_002e3f80(unsigned long, s32);
extern void FUN_002e3f60(s32, s32, s32);
extern void FUN_002ef440(void *);
extern void FUN_002ef4c0(void *);
extern void FUN_002ef7c0(void *);

void FUN_002ef680(TransitionTask *task)
{
    u8 parameters[0x28];
    TransitionWork *work = task->work;
    s16 state;
    TransitionStep next;

    FUN_002ee1c0((u8 *)work);
    FUN_002ecfd0(work, 1);
    state = FUN_002f24d0(work->transfer);
    switch (state) {
    case 6:
        FUN_002f24a0(work->transfer, parameters);
        FUN_002f2600(work->transfer);
        work->transfer = 0;
        if (FUN_002ee7a0(work, parameters) < 0) {
            TransitionStep retry;
            retry = FUN_002ef440;
            work->remaining = 300.0f;
            if (FUN_002ef440 == 0)
                retry = 0;
            else
                retry = FUN_002ef440;
            task->step = retry;
            return;
        }
        FUN_002ee9f0((u8 *)work);
        FUN_002edc50(work);
        work->phase = 4;
        FUN_002e3f80(0x3000, 0);
        FUN_002e3f60(6, -1, 0);
        next = FUN_002ef4c0;
        if (FUN_002ef4c0 == 0)
            next = 0;
        task->step = next;
        return;
    case 7:
        FUN_002f2600(work->transfer);
        work->transfer = 0;
        break;
    default:
        return;
    }
    next = FUN_002ef7c0;
    if (FUN_002ef7c0 == 0)
        next = 0;
    else
        next = FUN_002ef7c0;
    task->step = next;
}
