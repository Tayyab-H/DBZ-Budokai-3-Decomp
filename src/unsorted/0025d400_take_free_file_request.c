#include "m2c_prelude.h"

typedef struct { u8 bytes[0x64]; } FileRequestSlot;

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

extern volatile s32 D_00470764;
extern FileRecord **D_0047076C;
extern s32 D_00470770;

/* Reserve the next slot from the preallocated request pool. */
FileRequestSlot *take_free_file_request(void)
{
    s32 used;
    if (D_00470770 >= D_00470764)
        return 0;
    used = D_00470770;
    D_00470770 = used + 1;
    return (FileRequestSlot *)D_0047076C[used];
}
