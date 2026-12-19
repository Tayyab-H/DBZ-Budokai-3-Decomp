#include "m2c_prelude.h"

extern u8 *D_004708A4;
int strcmp_00127940(const char *, const char *);

typedef struct PoolEntry {
    u8 header[12];
    s32 value;
    u8 payload[48];
    const char *name;
    u8 tail[12];
} PoolEntry;

static inline PoolEntry *find_entry(u8 *pool, const char *name)
{
    s32 i;
    PoolEntry *entry = (PoolEntry *)(pool + 0x430);
    for (i = 0; i < 72; ++i, ++entry) {
        if (entry->name != NULL && strcmp_00127940(entry->name, name) == 0)
            return entry;
    }
    return NULL;
}

s32 FUN_00290ae0(const char *name, s32 value)
{
    PoolEntry *entry = find_entry(D_004708A4, name);
    if (entry == NULL)
        return -1;
    entry->value = value;
    return ((u32)entry - (u32)(D_004708A4 + 0x430)) / sizeof(*entry);
}
