#include "m2c_prelude.h"
#include "ordered_resource_record.h"
typedef struct {
    const void *position;
    u8 pad04[4];
    u8 *actor;
    u8 pad0C[8];
    s16 translation, resource;
} Request;
typedef struct {
    u8 pad00[8];
    void (*render)(u8 *);
    void (*retire)(void *);
    OrderedResourceRecord *record;
    u8 pad14[12];
    union { u128 align; f32 lane[4]; } position;
    u8 pad30[16];
    OrderedResourceDescriptorRoot *resource;
    u32 pad44;
    u32 bank;
    u8 pad4C[36];
} Effect;
typedef struct {
    u8 pad00[8];
    s32 base_index;
    u8 pad0C[8];
    
} ResourceTable;
M2C_UNK *FUN_00215320(s32,s64);
s32 FUN_00243dc0(s32);
void *memset_001258f8(void *, int, unsigned);
void FUN_00212480(u8 *);
void FUN_00212650(void *);
void FUN_0021a390(Request *arg)
{
    Effect *node = (Effect *)FUN_00215320(-1, 0x10);
    u8 *actor = arg->actor;
    if (node != 0) {
        u8 *payload;
        ResourceTable *table;
        s32 index;
        node->render = FUN_00212480;
        node->retire = FUN_00212650;
        payload = (u8 *)&node->position;
        memset_001258f8(payload, 0, 0x50);
        index = arg->resource;
        table = (ResourceTable *)(u32)FUN_00243dc0(*(s32 *)(actor+0x1350));
        node->record = create_ordered_resource_record_with_children(((OrderedResourceDescriptorRoot **)((u8 *)table + 0x14))[table->base_index + index], 0x04000002u, 0);
        if (node->record) {
            s32 translation;
            {
                const void *src = arg->position;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(src)
                    sqc2 vf1, 0(payload)
                }
            }
            translation = arg->translation;
            table = (ResourceTable *)(u32)FUN_00243dc0(*(s32 *)(actor+0x1350));
            *(OrderedResourceDescriptorRoot **)(payload+0x20) = ((OrderedResourceDescriptorRoot **)((u8 *)table + 0x14))[table->base_index + translation];
            *(u32 *)(payload+0x28) = (u32)*(s32 *)(actor+0x1350)*0x600u + 0x03004000u + (u32)(s32)arg->translation*0x30u;
        }
    }
}

