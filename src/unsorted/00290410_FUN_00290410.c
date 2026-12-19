#include "m2c_prelude.h"

extern u8 *D_004708A4;
void *memset_001258f8(void *, int, u32);

typedef struct PoolEntry PoolEntry;
struct PoolEntry {
    PoolEntry *next;
    PoolEntry **previous_link;
    s32 id;
    u8 reserved[0x44];
};

static inline PoolEntry *find_entry(u8 *pool, s32 id)
{
    s32 i;
    PoolEntry *entry = (PoolEntry *)(pool + 0x430);
    for (i = 0; i < 0x48; ++i, ++entry) {
        if (entry->id == id)
            return entry;
    }
    return NULL;
}

void FUN_00290410(void *id_record)
{
    s32 id;
    PoolEntry *entry;
    u8 *pool = D_004708A4;

    if (pool == NULL)
        return;
    id = *(const s32 *)id_record;
    if (id == -1)
        return;

    entry = find_entry(pool, id);
    if (entry != NULL) {
        *entry->previous_link = entry->next;
        if (entry->next != NULL)
            entry->next->previous_link = entry->previous_link;
        memset_001258f8(entry, 0, sizeof(*entry));
        entry->id = -1;
    }
}
