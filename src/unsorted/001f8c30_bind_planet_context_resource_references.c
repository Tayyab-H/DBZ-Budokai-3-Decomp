#include "m2c_prelude.h"
#include <stddef.h>
typedef struct PlanetEntry PlanetEntry;
typedef struct PlanetObject { u32 id; } PlanetObject;
struct PlanetEntry {
    u8 pad00[4];
    PlanetObject *object;
    u8 pad08[0x18];
};
typedef struct {
    u8 pad00[0x10];
    u32 key;
    PlanetObject *object;
    PlanetEntry *entry;
    u8 pad1C[4];
} PlanetSmallMember;
typedef struct {
    u8 pad00[0x1C];
    u32 key;
    PlanetObject *object;
    PlanetEntry *entry;
    u8 pad28[8];
} PlanetLargeMember;
typedef struct {
    u8 pad00[0x94];
    s32 small_count0, large_count0, small_count1, large_count1;
    u8 padA4[8];
    PlanetSmallMember *small0;
    PlanetLargeMember *large0;
    PlanetSmallMember *small1;
    PlanetLargeMember *large1;
} PlanetMemberSource;
typedef struct {
    u8 pad00[8];
    s32 count;
    PlanetEntry *records;
} PlanetCollectionRecord;
typedef char PlanetEntrySize[(sizeof(PlanetEntry) == 0x20) ? 1 : -1];
typedef char PlanetSmallSize[(sizeof(PlanetSmallMember) == 0x20) ? 1 : -1];
typedef char PlanetLargeSize[(sizeof(PlanetLargeMember) == 0x30) ? 1 : -1];
typedef char PlanetFirstCount[(offsetof(PlanetMemberSource, small_count0) == 0x94) ? 1 : -1];
typedef char PlanetFirstPlane[(offsetof(PlanetMemberSource, small0) == 0xAC) ? 1 : -1];

static void link_planet_record_members(void *source_record, PlanetCollectionRecord *collection)
{
    PlanetMemberSource *source = (PlanetMemberSource *)source_record;
    {
        s32 source_index;
        s32 child_index;
        u32 source_offset;
        u32 child_offset;
        PlanetObject *child;
        PlanetSmallMember *member;
        source_index = 0;
        if (source_index < source->small_count0) {
            source_offset = 0;
            do {
                child_index = 0;
                if (child_index < collection->count) {
                    child_offset = 0;
                    do {
                        member = ((PlanetSmallMember *)(source_offset + (u32)source->small0));
                        child = ((PlanetEntry *)((u8 *)collection->records + child_offset))->object;
                        if (child->id == member->key) {
                            member->object = child;
                            ((PlanetSmallMember *)(source_offset + (u32)source->small0))->entry = ((PlanetEntry *)((u8 *)collection->records + child_offset));
                        }
                        ++child_index;
                        child_offset += sizeof(PlanetEntry);
                    } while (child_index < collection->count);
                }
                ++source_index;
                source_offset += sizeof(PlanetSmallMember);
            } while (source_index < source->small_count0);
        }
    }
    {
        u32 source_offset;
        u32 child_offset;
        PlanetObject *child;
        PlanetLargeMember *member;
        s32 source_index;
        s32 child_index;
        source_index = 0;
        if (source_index < source->large_count0) {
            source_offset = 0;
            do {
                child_index = 0;
                if (child_index < collection->count) {
                    child_offset = 0;
                    do {
                        member = ((PlanetLargeMember *)(source_offset + (u32)source->large0));
                        child = ((PlanetEntry *)((u8 *)collection->records + child_offset))->object;
                        if (child->id == member->key) {
                            member->object = child;
                            ((PlanetLargeMember *)(source_offset + (u32)source->large0))->entry = ((PlanetEntry *)((u8 *)collection->records + child_offset));
                        }
                        ++child_index;
                        child_offset += sizeof(PlanetEntry);
                    } while (child_index < collection->count);
                }
                ++source_index;
                source_offset += sizeof(PlanetLargeMember);
            } while (source_index < source->large_count0);
        }
    }
    {
        u32 source_offset;
        u32 child_offset;
        PlanetObject *child;
        PlanetSmallMember *member;
        s32 source_index;
        s32 child_index;
        source_index = 0;
        if (source_index < source->small_count1) {
            source_offset = 0;
            do {
                child_index = 0;
                if (child_index < collection->count) {
                    child_offset = 0;
                    do {
                        member = ((PlanetSmallMember *)(source_offset + (u32)source->small1));
                        child = ((PlanetEntry *)((u8 *)collection->records + child_offset))->object;
                        if (child->id == member->key) {
                            member->object = child;
                            ((PlanetSmallMember *)(source_offset + (u32)source->small1))->entry = ((PlanetEntry *)((u8 *)collection->records + child_offset));
                        }
                        ++child_index;
                        child_offset += sizeof(PlanetEntry);
                    } while (child_index < collection->count);
                }
                ++source_index;
                source_offset += sizeof(PlanetSmallMember);
            } while (source_index < source->small_count1);
        }
    }
    {
        u32 source_offset;
        u32 child_offset;
        PlanetObject *child;
        PlanetLargeMember *member;
        s32 source_index;
        s32 child_index;
        source_index = 0;
        if (source_index < source->large_count1) {
            source_offset = 0;
            do {
                child_index = 0;
                if (child_index < collection->count) {
                    child_offset = 0;
                    do {
                        member = ((PlanetLargeMember *)(source_offset + (u32)source->large1));
                        child = ((PlanetEntry *)((u8 *)collection->records + child_offset))->object;
                        if (child->id == member->key) {
                            member->object = child;
                            ((PlanetLargeMember *)(source_offset + (u32)source->large1))->entry = ((PlanetEntry *)((u8 *)collection->records + child_offset));
                        }
                        ++child_index;
                        child_offset += sizeof(PlanetEntry);
                    } while (child_index < collection->count);
                }
                ++source_index;
                source_offset += sizeof(PlanetLargeMember);
            } while (source_index < source->large_count1);
        }
    }
}


typedef struct PlanetBindingSource {
    u8 pad00[4];
    s32 collection_count;
    u8 pad08[4];
    s32 small_count;
    s32 large_count;
    u8 pad14[0xC];
    void **collections;
    u8 pad24[4];
    PlanetSmallMember *small;
    PlanetLargeMember *large;
} PlanetBindingSource;
typedef struct PlanetContextRecord {
    u8 pad00[0x20];
    PlanetBindingSource *source;
    u8 pad24[0x10];
    PlanetCollectionRecord *collections;
    s32 child_count;
    PlanetEntry *children;
} PlanetContextRecord;
void bind_planet_context_resource_references(PlanetContextRecord *context)
{
    PlanetBindingSource *source = context->source;
    if (source->collection_count > 0) {
        s32 i = 0;
        if (i < source->collection_count) {
            u32 output_offset = 0;
            u32 source_offset = 0;
            do {
                link_planet_record_members(*(void **)((u8 *)source->collections + source_offset),
                    (PlanetCollectionRecord *)((u8 *)context->collections + output_offset));
                ++i;
                output_offset += 0x24u;
                source_offset += sizeof(void *);
            } while (i < source->collection_count);
        }
    }
    if (source->small_count > 0) {
        s32 child_index;
        u32 source_offset;
        u32 child_offset;
        PlanetObject *object;
        PlanetSmallMember *entry;
        s32 source_index;
        source_index = 0;
        if (source_index < source->small_count) {
            source_offset = 0;
            do {
                child_index = 0;
                if (child_index < context->child_count) {
                    child_offset = 0;
                    do {
                        entry = (PlanetSmallMember *)(source_offset + (u32)source->small);
                        object = ((PlanetEntry *)((u8 *)context->children + child_offset))->object;
                        if (object->id == entry->key) {
                            entry->object = object;
                            ((PlanetSmallMember *)(source_offset + (u32)source->small))->entry =
                                (PlanetEntry *)((u8 *)context->children + child_offset);
                        }
                        ++child_index;
                        child_offset += sizeof(PlanetEntry);
                    } while (child_index < context->child_count);
                }
                ++source_index;
                source_offset += sizeof(PlanetSmallMember);
            } while (source_index < source->small_count);
        }
    }
    if (source->large_count > 0) {
        u32 source_offset;
        u32 child_offset;
        PlanetObject *object;
        PlanetLargeMember *entry;
        s32 source_index;
        s32 child_index;
        source_index = 0;
        if (source_index < source->large_count) {
            source_offset = 0;
            do {
                child_index = 0;
                if (child_index < context->child_count) {
                    child_offset = 0;
                    do {
                        entry = (PlanetLargeMember *)(source_offset + (u32)source->large);
                        object = ((PlanetEntry *)((u8 *)context->children + child_offset))->object;
                        if (object->id == entry->key) {
                            entry->object = object;
                            ((PlanetLargeMember *)(source_offset + (u32)source->large))->entry =
                                (PlanetEntry *)((u8 *)context->children + child_offset);
                        }
                        ++child_index;
                        child_offset += sizeof(PlanetEntry);
                    } while (child_index < context->child_count);
                }
                ++source_index;
                source_offset += sizeof(PlanetLargeMember);
            } while (source_index < source->large_count);
        }
    }
}
