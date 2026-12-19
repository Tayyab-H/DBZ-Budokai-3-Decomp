#include "m2c_prelude.h"

/* These are the exact cross-unit slot view and native pool type used by
 * file_service.c and the accepted 0025D590 return-to-pool function. */
typedef struct {
    u8 bytes[0x5c];
} FileWorkSlot;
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
extern s32 D_0047077C;
extern s32 D_00470788;
extern FileRecord **D_00470784;
FileWorkSlot *take_free_file_work_item(void)
{
    s32 used;
    if (D_00470788 >= *(volatile s32 *)&D_0047077C) {
        return 0;
    }
    used = D_00470788;
    D_00470788 = used + 1;
    return (FileWorkSlot *)D_00470784[used];
}
