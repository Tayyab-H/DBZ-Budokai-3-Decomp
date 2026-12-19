#include "m2c_prelude.h"

typedef struct {
    u8 pad0[2];
    s16 class_index;
    u8 pad4[2];
    s8 type;
    u8 remaining[0xD];
} NodeFilterEntry;

typedef struct {
    u8 head[4];
    s8 capacity;
    u8 trailing[0x5B];
} NodeFilterClass;

typedef struct {
    u8 padding[0x1CF4];
    const u8 * volatile source;
    const u8 *table;
    u8 pad1CFC[0x10];
    s8 output[8];
} NodeFilter;

extern NodeFilterClass D_00447440[];

void FUN_001d79f0(NodeFilter *object)
{
    const NodeFilterEntry *entry = (const NodeFilterEntry *)(object->table + 0xD4);
    s32 i = 0;
    do {
        s8 *output = &object->output[i];
        *output = (s8)*(const s16 *)(object->source + 0x12);
        if (entry->type == 8)
            *output = 0;
        if (*output >= D_00447440[entry->class_index].capacity)
            *output = 0;
        ++i;
        ++entry;
    } while (i < 8);
}
