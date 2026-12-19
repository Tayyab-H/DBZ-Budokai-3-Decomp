#include "m2c_prelude.h"
typedef struct { f32 offset, remaining; s32 phase, slot; } MediaTaskWork;
typedef struct { u8 before_callback[0x1C]; void (*callback)(); u8 before_work[0x10]; MediaTaskWork work; } MediaTask;
s32 is_sofdec_playback_inactive_or_complete(s32);
void destroy_sofdec_playback_slot(s32);
void prepare_dual_context_records(u32);
extern void FUN_002e7f80();
static inline void set_frame(MediaTask *task, void (*next)()) {
    task->callback = (next == 0) ? 0 : next;
}
void FUN_002e8060(MediaTask *task)
{
    s32 id = task->work.slot;
    MediaTaskWork *work = &task->work;
    if (id >= 0) {
        if (!is_sofdec_playback_inactive_or_complete(id)) return;
        destroy_sofdec_playback_slot(work->slot);
        destroy_sofdec_playback_slot(-1);
        work->slot = -1;
    }
    prepare_dual_context_records(2);
    work->remaining = 50.0f;
    work->phase = 0;
    set_frame(task, FUN_002e7f80);
}
