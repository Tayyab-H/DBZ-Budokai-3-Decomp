#include "m2c_prelude.h"

typedef struct {
    u8 state;
    u8 reserved_01[0x53];
    f32 remaining;
} PresentationWork;

typedef struct {
    u8 reserved_00[0x1C];
    void (*step)(void);
    u8 reserved_20[0x10];
    PresentationWork *work;
} PresentationTask;

extern f32 D_004703BC;
extern void FUN_0027a4c0(u8 *);
extern void FUN_0027b7d0(void);

void FUN_0027b7e0(u8 *task_bytes)
{
    PresentationTask *task = (PresentationTask *)task_bytes;
    PresentationWork *work = task->work;
    f32 remaining;
    FUN_0027a4c0((u8 *)work);
    remaining = work->remaining - D_004703BC;
    work->remaining = remaining;
    if (remaining <= 0.0f) {
        work->state = 7;
        task->step = FUN_0027b7d0 == 0 ? 0 : FUN_0027b7d0;
    }
}
