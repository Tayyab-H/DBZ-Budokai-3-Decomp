#include "m2c_prelude.h"
typedef struct TaskRecord {
    u8 pad[0x1c];
    s32 frame_callback;
    volatile s32 retire_callback;
} TaskRecord;
typedef void (*TaskRetire)(TaskRecord *);

void retire_tcb_record(TaskRecord *record)
{
    if (record->frame_callback != -1) {
        if (record->retire_callback >= 1) {
            ((TaskRetire)record->retire_callback)(record);
        }
        record->frame_callback = -1;
    }
}
