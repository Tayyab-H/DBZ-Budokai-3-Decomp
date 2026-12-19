#include "m2c_prelude.h"

typedef struct { u8 prefix[0x18]; s32 *length; } IntroTimeline;
typedef struct {
    u8 prefix[0x2C];
    IntroTimeline *timeline;
    u8 gap0[0x158];
    s32 position;
    u32 reserved;
    s32 started;
    u8 gap1[0x2C];
    s32 finished;
} IntroState;
typedef struct TaskRecord {
    u8 pad[0x1c];
    s32 frame_callback;
    volatile s32 retire_callback;
} TaskRecord;
typedef struct {
    TaskRecord task;
    u8 private_gap[0xc];
    s32 timeout;
} IntroTask;

extern u8 *D_004707E0;
extern const u32 D_00452EC4[];
extern f32 D_004E0618[];
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void retire_tcb_record(TaskRecord *);

void FUN_00269ac0(TaskRecord *task)
{
    IntroState *state = (IntroState *)D_004707E0;
    if (state->finished) {
        retire_tcb_record(task);
        return;
    }
    if (state->position >= state->timeline->length[0]) {
        s32 remaining = --((IntroTask *)task)->timeout;
        if (remaining < 0) {
            u32 id;
            ((IntroState *)D_004707E0)->finished = 1;
            state = (IntroState *)D_004707E0;
            state->started = 1;
            state->position = 0;
            id = D_00452EC4[0];
            set_audio_route_gain(1, D_004E0618[0]);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, id | 0x20000, 0);
            retire_tcb_record(task);
        }
    }
}
