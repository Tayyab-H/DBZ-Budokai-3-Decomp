#include "m2c_prelude.h"

typedef union AmmAddress {
    u32 offset;
    u8 *pointer;
} AmmAddress;

typedef struct AmmObject {
    s32 type;
    u8 reserved[8];
    AmmAddress data;
} AmmObject;

typedef struct AmmHeader {
    u8 reserved[0x10];
    s32 object_count;
    AmmAddress objects;
    s32 value_count;
    AmmAddress optional_data;
} AmmHeader;

typedef struct AmmPair {
    AmmAddress first, second;
} AmmPair;

typedef struct AmmTriple {
    AmmAddress first, second, third;
} AmmTriple;

typedef char AmmAddressSize[sizeof(AmmAddress) == 4 ? 1 : -1];
typedef char AmmObjectSize[sizeof(AmmObject) == 0x10 ? 1 : -1];
typedef char AmmHeaderSize[sizeof(AmmHeader) == 0x20 ? 1 : -1];
typedef char AmmPairSize[sizeof(AmmPair) == 8 ? 1 : -1];
typedef char AmmTripleSize[sizeof(AmmTriple) == 12 ? 1 : -1];

/* Relocate AMM offsets in the writable asset before the dispatcher marks it loaded. */
void FUN_0012c910(u8 *buffer)
{
    AmmHeader *header = (AmmHeader *)buffer;
    s32 i;

    if (header->object_count <= 0)
        return;
    if (!header->objects.offset)
        return;
    header->objects.pointer = buffer + header->objects.offset;
    if (header->optional_data.offset)
        header->optional_data.pointer = buffer + header->optional_data.offset;

    for (i = 0; i < header->object_count; ++i) {
        AmmObject *objects = (AmmObject *)header->objects.pointer;
        if (objects[i].data.offset) {
            AmmObject *src = (AmmObject *)header->objects.pointer;
            u8 *value = buffer + src[i].data.offset;
            AmmObject *dest = (AmmObject *)header->objects.pointer;
            dest[i].data.pointer = value;
            switch (((AmmObject *)header->objects.pointer)[i].type) {
            case 9: {
                AmmObject *entry = (AmmObject *)header->objects.pointer;
                AmmPair *pairs = (AmmPair *)entry[i].data.pointer;
                s32 j;
                for (j = 0; j < header->value_count; ++j) {
                    if (pairs[j].first.offset)
                        pairs[j].first.pointer = buffer + pairs[j].first.offset;
                    if (pairs[j].second.offset)
                        pairs[j].second.pointer = buffer + pairs[j].second.offset;
                }
                break;
            }
            case 25: {
                AmmObject *entry = (AmmObject *)header->objects.pointer;
                AmmTriple *triples = (AmmTriple *)entry[i].data.pointer;
                s32 j;
                for (j = 0; j < header->value_count; ++j) {
                    if (triples[j].first.offset)
                        triples[j].first.pointer = buffer + triples[j].first.offset;
                    if (triples[j].second.offset)
                        triples[j].second.pointer = buffer + triples[j].second.offset;
                    if (triples[j].third.offset)
                        triples[j].third.pointer = buffer + triples[j].third.offset;
                }
                break;
            }
            }
        }
    }
}

