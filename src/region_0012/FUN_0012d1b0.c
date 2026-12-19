#include "m2c_prelude.h"

typedef union AmpDataAddress {
    u32 offset;
    u8 *pointer;
} AmpDataAddress;

typedef union AmpTableAddress {
    u32 offset;
    AmpDataAddress *pointer;
} AmpTableAddress;

typedef struct AmpDescriptor {
    u8 unknown[12];
    AmpTableAddress row;
} AmpDescriptor;

typedef union AmpDescriptorAddress {
    u32 offset;
    AmpDescriptor *pointer;
} AmpDescriptorAddress;

typedef struct AmpHeader {
    u8 prefix[0x10];
    s32 descriptor_count;
    AmpDescriptorAddress descriptors;
    s32 fields_per_row;
    AmpDataAddress optional_data;
} AmpHeader;

typedef char AmpDataAddressWidth[sizeof(AmpDataAddress) == 4 ? 1 : -1];
typedef char AmpDescriptorWidth[sizeof(AmpDescriptor) == 0x10 ? 1 : -1];
typedef char AmpHeaderWidth[sizeof(AmpHeader) == 0x20 ? 1 : -1];

/* Relocate descriptor and row offsets relative to the start of the AMP member. */
void FUN_0012d1b0(u8 *buffer)
{
    AmpHeader *header = (AmpHeader *)buffer;
    s32 i;

    if (header->descriptor_count > 0 && header->descriptors.offset != 0) {
        header->descriptors.pointer = (AmpDescriptor *)(buffer + header->descriptors.offset);
        if (header->optional_data.offset)
            header->optional_data.pointer = buffer + header->optional_data.offset;

        for (i = 0; i < header->descriptor_count; ++i) {
            if (header->descriptors.pointer[i].row.offset) {
                s32 j;

                header->descriptors.pointer[i].row.pointer =
                    (AmpDataAddress *)(buffer + header->descriptors.pointer[i].row.offset);

                for (j = 0; j < header->fields_per_row; ++j) {
                    if (header->descriptors.pointer[i].row.pointer[j].offset)
                        header->descriptors.pointer[i].row.pointer[j].pointer =
                            buffer + header->descriptors.pointer[i].row.pointer[j].offset;
                }
            }
        }
    }
}