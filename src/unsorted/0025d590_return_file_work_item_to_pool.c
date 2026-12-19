#include "m2c_prelude.h"

typedef struct FileRecord {
    u8 kind;
    s8 active;
    char path[0x3a];
    s32 field3c;
    u8 pad40[0x10];
    void *volatile allocation;
    u32 field54;
    u32 field58;
} FileRecord;

extern s32 D_00470788;
extern FileRecord **D_00470784;
void release_pool_block(void *);
void return_file_work_item_to_pool(FileRecord *record)
{
    s32 index;
    if (record->active != 0 && record->allocation != 0) {
        release_pool_block(record->allocation);
    }
    record->path[0] = 0;
    record->field3c = -1;
    record->allocation = 0;
    record->field54 = 0;
    index = --D_00470788;
    D_00470784[index] = record;
}
