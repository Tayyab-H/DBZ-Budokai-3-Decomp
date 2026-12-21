#include "m2c_prelude.h"
#include "ordered_resource_record.h"

typedef union RegistrationVector {
    u128 alignment;
    float components[4];
} RegistrationVector;

typedef struct RegistrationFrame {
    RegistrationVector origin;
    OrderedResourceRegistrationContext context;
} RegistrationFrame;

typedef char RegistrationFrameLayout[
    offsetof(RegistrationFrame, context) == 0x10 &&
    sizeof(RegistrationFrame) == 0x30 ? 1 : -1];

extern s32 D_00470650;
extern OrderedResourceRecord *D_0051FA40[128];
extern OrderedResourceRecord D_00568440;
extern OrderedResourceRecord D_00568480;
extern void *memset_001258f8(void *, int, unsigned);

OrderedResourceRecord *create_ordered_resource_record_with_children(
    OrderedResourceDescriptorRoot *descriptor_root, uint32_t record_flags, int32_t sort_key)
{
    OrderedResourceRecord *record;
    OrderedResourceRecord *cursor;
    OrderedResourceDescriptor *descriptor;
    RegistrationFrame frame;

    record = D_0051FA40[D_00470650++];
    if (D_00470650 >= 0x80)
        D_00470650 = 0;
    memset_001258f8(record, 0, sizeof(*record));
    record->flags_08 = record_flags;
    record->sort_key_0c = sort_key;

    {
        u8 *position = record->opaque_10_2f;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(position)
        }
    }
    {
        u8 *direction = record->opaque_10_2f + 0x10;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(direction)
        }
    }

    cursor = D_00568440.next_00;
    while (cursor != &D_00568480 && !(sort_key < cursor->sort_key_0c))
        cursor = cursor->next_00;
    cursor->previous_04->next_00 = record;
    record->previous_04 = cursor->previous_04;
    cursor->previous_04 = record;
    record->next_00 = cursor;

    descriptor = (OrderedResourceDescriptor *)
        ((u8 *)descriptor_root + descriptor_root->descriptor_chain_offset_0c);
    {
        RegistrationVector *vector = &frame.origin;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(vector)
        }
    }

    goto test;
dispatch:
    {
        uint32_t kind;
        DescriptorProcessingRecord *registered;
        frame.context.resource_parent = record;
        frame.context.descriptor = descriptor;
        frame.context.input_vector_10 = frame.origin.components;
        frame.context.input_vector_14 = frame.origin.components;
        frame.context.input_vector_18 = frame.origin.components;
        frame.context.input_vector_1c = frame.origin.components;
        kind = descriptor->kind_flags_04 & 0xffff0000u;
        switch (kind) {
        case 0x10000u:
            registered = (DescriptorProcessingRecord *)
                process_ordered_resource_descriptor_kind_0x10000(&frame.context);
            registered->flags_08 |= 0x2000u;
            break;
        case 0x20000u:
            registered = (DescriptorProcessingRecord *)
                process_ordered_resource_descriptor_kind_0x20000(&frame.context);
            registered->flags_08 |= 0x2000u;
            break;
        }
    }
    descriptor = descriptor->next_28;
test:
    if (descriptor != 0)
        goto dispatch;
    return record;
}
