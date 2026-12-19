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

void link_planet_record_members(void *source_record, PlanetCollectionRecord *collection)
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
