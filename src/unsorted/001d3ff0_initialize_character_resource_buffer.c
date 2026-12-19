#include "m2c_prelude.h"
#include <stddef.h>

typedef struct FactoryEntry FactoryEntry;
struct FactoryEntry {
    u8 data00[0x38];
    FactoryEntry *next;
    u8 data3c[0x14];
};
typedef struct {
    u8 data00[0x14];
    FactoryEntry *entries;
} MotionFactory;
typedef struct {
    u8 data00[4];
    MotionFactory *factory;
} MotionContext;
typedef struct RuntimeSlot RuntimeSlot;
struct RuntimeSlot {
    u8 data00[0x120];
    RuntimeSlot *previous, *next;
    FactoryEntry *entry;
    u8 data12c[4];
};
typedef struct {
    char name[0x1C];
    s16 slot_count, secondary_count;
    u8 data20[0x50];
} BufferSource;
typedef struct {
    MotionContext *motion;
    RuntimeSlot *slots;
    s32 slot_count;
    const BufferSource *source;
    u8 data10[0x80];
    s16 secondary_indices[8];
    RuntimeSlot embedded_slots[16];
} ResourceBuffer;

typedef char ResourceBufferLayout[(sizeof(FactoryEntry)==0x50 &&
    sizeof(BufferSource)==0x70 && sizeof(RuntimeSlot)==0x130 &&
    sizeof(ResourceBuffer)==0x13A0 &&
    offsetof(ResourceBuffer, secondary_indices)==0x90) ? 1 : -1];

extern s32 find_motion_factory_entry(const MotionFactory *, const char *);
extern void refresh_character_resource_buffer_transforms(ResourceBuffer *);

void initialize_character_resource_buffer(ResourceBuffer *record, MotionContext *motion)
{
    const BufferSource *source;
    MotionFactory *factory;
    FactoryEntry *entry;
    RuntimeSlot *slot, *previous;
    s32 index, count;

    if (record == NULL || motion == NULL) {
        return;
    }
    source = record->source;
    index = find_motion_factory_entry(motion->factory, source->name);
    if (index < 0) {
        return;
    }

    factory = motion->factory;
    count = source->slot_count;
    entry = &factory->entries[index];
    if (count == 0) {
        FactoryEntry *tail = entry;
        do {
            tail = tail->next;
            ++count;
        } while (tail != NULL);
    }

    record->slot_count = count;
    record->motion = motion;
    previous = NULL;
    record->source = source;
    slot = record->slots;
    for (index = 0; index < count && entry != NULL; ++index) {
        slot->entry = entry;
        slot->previous = previous;
        if (previous != NULL) {
            previous->next = slot;
        }
        entry = entry->next;
        previous = slot;
        ++slot;
    }

    {
        const char *name = (const char *)source + 0x70;
        s32 secondary = 0;
        if (secondary < source->secondary_count) {
            u8 *result = (u8 *)record;
            do {
                *(s16 *)(result + 0x90) = (s16)find_motion_factory_entry(motion->factory, name);
                ++secondary;
                name += 0x20;
                result += 2;
            } while (secondary < source->secondary_count);
        }
    }
    refresh_character_resource_buffer_transforms(record);
}
