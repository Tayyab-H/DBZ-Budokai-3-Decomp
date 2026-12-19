#include "m2c_prelude.h"

typedef union AmcDataAddress {
    u32 offset;
    u8 *pointer;
} AmcDataAddress;

typedef struct AmcDescriptor {
    u32 kind;
    u8 unknown[8];
    AmcDataAddress payload;
} AmcDescriptor;

typedef union AmcDescriptorAddress {
    u32 offset;
    AmcDescriptor *pointer;
} AmcDescriptorAddress;

typedef struct AmcHeader {
    u8 prefix[0x10];
    s32 descriptor_count;
    AmcDescriptorAddress descriptors;
    u32 unknown18;
    AmcDataAddress optional_data;
} AmcHeader;

typedef struct AmcFields {
    AmcDataAddress first;
    AmcDataAddress second;
    AmcDataAddress third;
} AmcFields;

typedef struct AmcExtendedFields {
    AmcFields common;
    AmcDataAddress fourth;
} AmcExtendedFields;

typedef char AmcDataAddressWidth[sizeof(AmcDataAddress) == 4 ? 1 : -1];
typedef char AmcDescriptorWidth[sizeof(AmcDescriptor) == 0x10 ? 1 : -1];
typedef char AmcHeaderWidth[sizeof(AmcHeader) == 0x20 ? 1 : -1];
typedef char AmcFieldsWidth[sizeof(AmcFields) == 0xC ? 1 : -1];
typedef char AmcExtendedFieldsWidth[sizeof(AmcExtendedFields) == 0x10 ? 1 : -1];

/* Relocate the descriptor table and its payloads relative to the AMC member. */
void FUN_0012ce00(u8 *buffer)
{
    AmcHeader *header = (AmcHeader *)buffer;
    s32 i;

    if (header->descriptor_count > 0 && header->descriptors.offset != 0) {
        header->descriptors.pointer = (AmcDescriptor *)(buffer + header->descriptors.offset);
        if (header->optional_data.offset)
            header->optional_data.pointer = buffer + header->optional_data.offset;

        for (i = 0; i < header->descriptor_count; ++i) {
            if (header->descriptors.pointer[i].payload.offset) {
                AmcFields *fields;
                u32 kind;

                header->descriptors.pointer[i].payload.pointer =
                    buffer + header->descriptors.pointer[i].payload.offset;
                fields = (AmcFields *)header->descriptors.pointer[i].payload.pointer;
                kind = header->descriptors.pointer[i].kind;
                switch (kind) {
                case 0x1D:
                    if (((AmcExtendedFields *)fields)->fourth.offset)
                        ((AmcExtendedFields *)fields)->fourth.pointer =
                            buffer + ((AmcExtendedFields *)fields)->fourth.offset;
                    /* Fall through to the three shared fields. */
                case 0x0D:
                    if (fields->first.offset)
                        fields->first.pointer = buffer + fields->first.offset;
                    if (fields->second.offset)
                        fields->second.pointer = buffer + fields->second.offset;
                    if (fields->third.offset)
                        fields->third.pointer = buffer + fields->third.offset;
                    break;
                }
            }
        }
    }
}