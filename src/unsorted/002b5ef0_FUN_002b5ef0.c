#include "m2c_prelude.h"

typedef struct {
    u8 reserved[0x30];
    void *allocation;
} RegisteredTask;
typedef struct {
    RegisteredTask *first_task;
    RegisteredTask *second_task;
    s32 remaining_frames;
    s32 request_a, request_b;
    void *pool_a, *pool_b;
} ResourceReleaseRecord;

extern ResourceReleaseRecord *D_00470908;
extern void release_file_request(s32, s32);
extern void release_pool_block(void *);
extern void retire_tcb_record(RegisteredTask *);

void FUN_002b5ef0(void)
{
    ResourceReleaseRecord *record = D_00470908;
    RegisteredTask *task;
    s32 request;
    void *block;
    if (record->remaining_frames != 0) {
        --record->remaining_frames;
        return;
    }
    request = record->request_a;
    if (request != 0)
        release_file_request(request, 0);
    request = record->request_b;
    if (request != 0)
        release_file_request(request, 0);
    block = record->pool_a;
    if (block != 0)
        release_pool_block(block);
    block = record->pool_b;
    if (block != 0)
        release_pool_block(block);
    task = record->first_task;
    if (task != 0)
        retire_tcb_record(task);
    task = record->second_task;
    if (task != 0) {
        release_pool_block(task->allocation);
        retire_tcb_record(record->second_task);
    }
    release_pool_block(record);
    D_00470908 = 0;
}
