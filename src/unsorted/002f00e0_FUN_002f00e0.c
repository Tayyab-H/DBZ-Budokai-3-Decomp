#include "m2c_prelude.h"

typedef struct {
    s16 state;
    s16 reserved_02;
    s16 phase;
    u8 reserved_06[0x16];
    f32 remaining;
} TransitionWork;
typedef void (*TransitionStep)(u8 *);
typedef struct {
    u8 prefix[0x1C];
    TransitionStep step;
    u8 pad_20[0x10];
    TransitionWork *work;
} TransitionTask;

extern f32 D_004703BC;
extern void FUN_002ee1c0(u8 *);
extern void FUN_002ef7c0(u8 *);

void FUN_002f00e0(u8 *task_bytes)
{
    TransitionTask *task = (TransitionTask *)task_bytes;
    TransitionWork *work = task->work;
    f32 remaining;
    FUN_002ee1c0((u8 *)work);
    remaining = work->remaining - D_004703BC;
    work->remaining = remaining;
    if (remaining <= 0.0f) {
        work->state = 3;
        work->phase = 2;
        task->step = FUN_002ef7c0 == 0 ? 0 : FUN_002ef7c0;
    }
}
