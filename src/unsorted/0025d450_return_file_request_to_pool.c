#include "m2c_prelude.h"

typedef struct FileRecord {
    u8 kind;
    s8 active;
    u8 device;
    u8 pad03;
    u16 field04;
    char path[0x3a];
    s32 work_option;
    u32 file_id;
    u32 field48;
    u32 field4c;
    u32 field50;
    void *volatile allocation;
    struct FileRecord *newer;
    struct FileRecord *older;
    u32 field60;
} FileRecord;

extern s32 D_00470770;
extern FileRecord **D_0047076C;
void release_pool_block(void *);
void return_file_request_to_pool(FileRecord *record)
{
    s32 index;
    if (record->active != 0 && record->allocation != 0) {
        release_pool_block(record->allocation);
    }
    record->active = 1;
    record->path[0] = 0;
    record->work_option = 0;
    record->field4c = 0;
    record->allocation = 0;
    record->field04 = 0;
    record->older = 0;
    record->newer = 0;
    index = --D_00470770;
    D_0047076C[index] = record;
}
