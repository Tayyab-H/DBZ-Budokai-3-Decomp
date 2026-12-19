#include "m2c_prelude.h"

typedef struct { s32 words[2]; } Entry;
typedef struct { Entry entries[4]; } __attribute__((aligned(16))) EntryBlock;
typedef struct { u8 *data; u8 pad[0x1C]; s32 count; } Context;
s32 FUN_002ca7d0(void *, Entry *);
extern EntryBlock D_00456640;
extern Context *D_0047091C;

s32 FUN_002cafa0(void)
{
    EntryBlock local = D_00456640;
    s32 i;
    s32 *count;
    u8 *object;
    Entry *entry;
    u8 *data;
    entry = local.entries;
    count = &D_0047091C->count;
    data = D_0047091C->data;
    object = data + 0x1360;
    if (data[0xCB2] == 0x40) {
        i = 0;
        do {
            if (FUN_002ca7d0(object, entry) != 0) {
                *count += 1;
            }
            i += 1;
            entry++;
        } while (i < 4);
    }
    if (*count > 0) {
        return 1;
    }
    return 0;
}
