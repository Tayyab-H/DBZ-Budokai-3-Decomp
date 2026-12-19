#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    volatile u32 priority;
    void (*frame_callback)(tcb_record *);
    void (*retire_callback)(tcb_record *);
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};

typedef struct {
    u8 opaque00[0x0C];
    s8 phase;
    u8 reserved0d;
    u16 flags;
    s16 resource_index;
    u8 reserved12[2];
    f32 elapsed;
} VisualResourceWork;

extern void FUN_00280c70(tcb_record *);

void FUN_00280e40(tcb_record *task, s16 resource_id)
{
    VisualResourceWork *work = (VisualResourceWork *)((u8 *)task + 0x30);
    work->phase = 0;
    work->resource_index = resource_id;
    work->elapsed = 0.0f;
    work->flags &= (u16)~2;
    task->frame_callback = FUN_00280c70 == 0 ? 0 : FUN_00280c70;
}
