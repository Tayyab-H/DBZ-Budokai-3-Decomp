#include "m2c_prelude.h"
#include "ordered_resource_record.h"
typedef union { u128 alignment; f32 lane[4]; } Vector;
typedef struct { Vector origin; OrderedResourceRegistrationContext context; } Frame;
extern s32 D_00470650;
extern OrderedResourceRecord *D_0051FA40[128];
extern OrderedResourceRecord D_00568440,D_00568480;
extern void *memset_001258f8(void *,s32,u32);
OrderedResourceRecord *create_ordered_resource_record_for_descriptor(OrderedResourceDescriptor *descriptor,u32 flags,s32 sort_key) {
    OrderedResourceRecord *record;
    OrderedResourceRecord *cursor;
    DescriptorProcessingRecord *registered;
    Frame frame;
    u32 kind;
    record=D_0051FA40[D_00470650++];
    if(D_00470650>=0x80) D_00470650=0;
    memset_001258f8(record,0,sizeof(*record));
    record->flags_08=flags;
    record->sort_key_0c=sort_key;
    {
        u8 *dst=record->opaque_10_2f;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(dst)
        }
    }
    {
        u8 *dst=record->opaque_10_2f+0x10;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(dst)
        }
    }
    cursor=D_00568440.next_00;
    while(cursor!=&D_00568480 && !(sort_key<cursor->sort_key_0c)) cursor=cursor->next_00;
    cursor->previous_04->next_00=record;
    record->previous_04=cursor->previous_04;
    cursor->previous_04=record;
    record->next_00=cursor;
    {
        f32 *dst=frame.origin.lane;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(dst)
        }
    }
    frame.context.input_vector_10=frame.origin.lane;
    frame.context.input_vector_14=frame.origin.lane;
    frame.context.input_vector_18=frame.origin.lane;
    frame.context.input_vector_1c=frame.origin.lane;
    frame.context.resource_parent=record;
    frame.context.descriptor=descriptor;
    kind=descriptor->kind_flags_04&0xFFFF0000u;
    switch(kind) {
    case 0x10000u:
        registered=process_ordered_resource_descriptor_kind_0x10000(&frame.context);
        registered->flags_08|=0x2000u;
        break;
    case 0x20000u:
        registered=process_ordered_resource_descriptor_kind_0x20000(&frame.context);
        registered->flags_08|=0x2000u;
        break;
    }
    return record;
}
