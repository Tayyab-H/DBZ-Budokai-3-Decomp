#include "m2c_prelude.h"

typedef union AmlMemberAddress {
    u32 offset;
    u8 *pointer;
} AmlMemberAddress;

typedef struct AmlDescriptor {
    u32 kind;
    u8 unknown[8];
    AmlMemberAddress payload;
} AmlDescriptor;

typedef union AmlDescriptorAddress {
    u32 offset;
    AmlDescriptor *pointer;
} AmlDescriptorAddress;

typedef struct AmlHeader {
    u8 prefix[0x10];
    s32 descriptor_count;
    AmlDescriptorAddress descriptors;
    u32 unknown18;
    AmlMemberAddress optional_data;
} AmlHeader;

typedef char AmlMemberAddressWidth[sizeof(AmlMemberAddress) == 4 ? 1 : -1];
typedef char AmlDescriptorWidth[sizeof(AmlDescriptor) == 0x10 ? 1 : -1];
typedef char AmlHeaderWidth[sizeof(AmlHeader) == 0x20 ? 1 : -1];

/* Convert AML asset offsets to pointers relative to the enclosing member. */
void FUN_0012cf50(u8 *buffer)
{
    AmlHeader *header = (AmlHeader *)buffer;
    s32 i;

    if (header->descriptor_count > 0 && header->descriptors.offset != 0) {
        header->descriptors.pointer =
            (AmlDescriptor *)(buffer + header->descriptors.offset);
        if (header->optional_data.offset)
            header->optional_data.pointer = buffer + header->optional_data.offset;

        for (i = 0; i < header->descriptor_count; ++i) {
            if (header->descriptors.pointer[i].payload.offset) {
                AmlMemberAddress *pair;
                AmlMemberAddress *triple;
                AmlMemberAddress *first_fields;
                AmlMemberAddress *extended;
                u32 kind;

                header->descriptors.pointer[i].payload.pointer =
                    buffer + header->descriptors.pointer[i].payload.offset;
                pair = (AmlMemberAddress *)header->descriptors.pointer[i].payload.pointer;
                triple = (AmlMemberAddress *)header->descriptors.pointer[i].payload.pointer;
                first_fields = (AmlMemberAddress *)header->descriptors.pointer[i].payload.pointer;
                extended = (AmlMemberAddress *)header->descriptors.pointer[i].payload.pointer;
                kind = header->descriptors.pointer[i].kind;

                switch (kind) {
                case 0x0A:
                    if (pair[0].offset)
                        pair[0].pointer = (u8 *)(pair[0].offset + (u32)buffer);
                    if (pair[1].offset)
                        pair[1].pointer = (u8 *)(pair[1].offset + (u32)buffer);
                    break;
                case 0x09:
                    if (first_fields[0].offset)
                        first_fields[0].pointer = (u8 *)(first_fields[0].offset + (u32)buffer);
                    if (extended[2].offset)
                        first_fields[1].pointer = (u8 *)(first_fields[1].offset + (u32)buffer);
                    break;
                case 0x29:
                    if (first_fields[0].offset)
                        triple[0].pointer = (u8 *)(triple[0].offset + (u32)buffer);
                    if (extended[2].offset)
                        triple[1].pointer = (u8 *)(triple[1].offset + (u32)buffer);
                    if (triple[2].offset)
                        triple[2].pointer = (u8 *)(triple[2].offset + (u32)buffer);
                    break;
                case 0x4B:
                    if (first_fields[0].offset)
                        extended[0].pointer = (u8 *)(extended[0].offset + (u32)buffer);
                    if (extended[1].offset)
                        extended[1].pointer = (u8 *)(extended[1].offset + (u32)buffer);
                    if (extended[2].offset)
                        extended[2].pointer = (u8 *)(extended[2].offset + (u32)buffer);
                    if (extended[3].offset)
                        extended[3].pointer = (u8 *)(extended[3].offset + (u32)buffer);
                    break;
                }
            }
        }
    }
}
