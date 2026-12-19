#include "m2c_prelude.h"
#include <stdint.h>
#include "resource_mapping.h"

typedef struct Record Record;
typedef struct EffectCallback EffectCallback;
extern Record *register_priority_ordered_record(u32, const char *, void *, void (*)(void *), void (*)());
extern void *get_context_record_by_index(u32, u32);
extern s32 get_resource_header_entry(u8 *, s32);
extern void *create_motion_object(ResourceDescriptorHeader *, s32, s32);
extern void *memset_001258f8(void *, s32, u32);
extern void apply_render_parameter_pair_if_second_nonzero(u32, f32, f32);
extern void FUN_00247f70(void *);
extern void FUN_00247e00();
extern void FUN_00247c80(EffectCallback *);
extern void FUN_00247ab0(EffectCallback *);
extern void FUN_002479b0(void *);

extern char D_0046ADA0[], D_0046ADB0[], D_0046ADC0[];
extern s32 D_00470734;
extern Record *D_00470740, *D_00470744;
extern u8 *D_0051CD0C[];

typedef struct { u8 prefix[0x20]; s32 flags; u8 links[0xc]; u8 state[0x80]; } RegistryLayout;

/* Same render-cache transition as FUN_002479b0; stock inlines it here. */
static inline void set_scene_cache(Record *record)
{
    u8 *state = (u8 *)record + 0x30;
    u8 *object;
    s32 key;
    u8 *cache;
    s32 i;
    s32 offset;
    switch (D_00470734) {
    case 0:
        *((s32 *)(state + 0x14)) = 0x10000;
        break;
    case 1:
        *((s32 *)(state + 0x14)) = 0x10000;
        break;
    case 2:
        *((s32 *)(state + 0x14)) = 0x10001;
        break;
    case 3:
        *((s32 *)(state + 0x14)) = 0x10000;
        break;
    }
    object = *((u8 **)(state + 8));
    key = *((s32 *)(state + 0x14));
    cache = object + 0x41C;
    if (*((s32 *)cache) != key) {
        if (0 < *((s32 *)(object + 0x418))) {
            i = 0;
            offset = 0;
            do {
                i += 1;
                *((s32 *)(*((u8 **)(cache + 0x10)) + offset + 0x30)) = -1;
                *((s32 *)(*((u8 **)(cache + 0x10)) + offset + 0x34)) = -1;
                *((s32 *)(*((u8 **)(cache + 0x10)) + offset + 0x38)) = -1;
                offset += 0x40;
            } while (i < *((s32 *)(object + 0x418)));
        }
        *((f32 *)(cache + 0xC)) = -1.0f;
    }
    *((s32 *)cache) = key;
    *((f32 *)(*((u8 **)(state + 8)) + 0x424)) = 0.0f;
    apply_render_parameter_pair_if_second_nonzero((u32)(uintptr_t)*((u8 **)(state + 8)), 0.0f, 1.0f);
}

void FUN_00247ff0(void)
{
    u8 *context;
    s32 track;

    memset_001258f8(&D_00470740, 0, 4);
    track = get_resource_header_entry(*D_0051CD0C, 0x27F);
    context = get_context_record_by_index(0, 0);
    {
        Record *record;
        u8 *state;
        record = register_priority_ordered_record(0x84000000, D_0046ADA0, context,
            FUN_00247f70, FUN_00247e00);
        state = (u8 *)record + 0x30;
        *((s32 *)((u8 *)record + 0x20)) &= ~0x100;
        *((s32 *)((u8 *)record + 0x20)) |= 0x100;
        D_00470740 = record;
        memset_001258f8(state, 0, 4);
        *((s32 *)state) = track;
        *((s32 *)(state + 0x1C)) = 1;
        *((ResourceDescriptorHeader **)(state + 0xC)) = initialize_resource_descriptor(*((u8 **)(*((u8 **)context) + 8)), 0);
        *((u8 **)(state + 8)) = create_motion_object(*((ResourceDescriptorHeader **)(state + 0xC)), 0, 0);
        populate_object_resource_match_indices(*((u8 **)(state + 8)), 0,
            *((u8 **)(*((u8 **)(*((u8 **)context) + 0xC)) + 4)));
        FUN_00247c80((EffectCallback *)record);
        *((void (**)(EffectCallback *))(state + 0x24)) = FUN_00247c80;

    }
    {
        Record *record;
        u8 *state;
        record = register_priority_ordered_record(0x84000000, D_0046ADB0, context,
            FUN_00247f70, FUN_00247e00);
        state = (u8 *)record + 0x30;
        *((s32 *)((u8 *)record + 0x20)) &= ~0x100;
        *((s32 *)((u8 *)record + 0x20)) |= 0x100;
        D_00470744 = record;
        memset_001258f8(state, 0, 4);
        *((s32 *)state) = track;
        *((s32 *)(state + 0x1C)) = 2;
        *((ResourceDescriptorHeader **)(state + 0xC)) = initialize_resource_descriptor(*((u8 **)(*((u8 **)context) + 8)), 0);
        *((u8 **)(state + 8)) = create_motion_object(*((ResourceDescriptorHeader **)(state + 0xC)), 0, 0);
        populate_object_resource_match_indices(*((u8 **)(state + 8)), 0,
            *((u8 **)(*((u8 **)(*((u8 **)context) + 0xC)) + 4)));
        FUN_00247ab0((EffectCallback *)record);
        *((void (**)(EffectCallback *))(state + 0x24)) = FUN_00247ab0;

        context = get_context_record_by_index(0, 1);
        record = register_priority_ordered_record(0x84000000, D_0046ADC0, context,
            FUN_00247f70, FUN_00247e00);
        state = ((RegistryLayout *)record)->state;
        ((RegistryLayout *)record)->flags &= ~0x100;
        ((RegistryLayout *)record)->flags |= 0x100;
        memset_001258f8(state, 0, 4);
        *((u8 **)(state + 8)) = **((u8 ***)(context + 8));
        set_scene_cache(record);
        *((void (**)(void *))(state + 0x24)) = FUN_002479b0;
    }
}
