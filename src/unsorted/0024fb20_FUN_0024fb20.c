#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "character_animation_state.h"

typedef union EffectVector {
    u128 qword;
    f32 lanes[4];
} EffectVector;

typedef struct EffectRecord EffectRecord;
typedef struct EffectSetup {
    f32 timer;
    u32 flags;
    u8 *owner;
    u8 *params;
    EffectVector anchor;
    EffectVector position;
    EffectVector unused30;
    u32 goal_word;
    OrderedResourceRecord *volatile resource;
    u32 unused48;
    f32 time_limit;
    f32 elapsed;
} EffectSetup;

extern u8 *D_0046FE54;
extern void FUN_0020d400(EffectVector *, const void *, u32);
extern void FUN_002499a0(u8 *, const EffectVector *, u8 *, u8 *, f32);
extern OrderedResourceDescriptorRoot *FUN_0020b020(s32, s32, s32);
extern void FUN_00209b50(EffectRecord *, const u128 *, s32);

void FUN_0024fb20(u8 *entry)
{
    EffectSetup *effect = (EffectSetup *)entry;
    u8 *params;
    u8 *owner = effect->owner;
    u8 *globals = D_0046FE54;
    s32 mode;
    EffectVector delta;
    OrderedResourceDescriptorRoot *root;
    u32 flags;

    params = effect->params;
    mode = *(s32 *)(owner + 0x1350);
    effect->goal_word = *(u32 *)(globals + 0x10);
    FUN_0020d400(&effect->anchor, owner, 1);
    {
        EffectVector *dest = &effect->position;
        const EffectVector *source = &effect->anchor;
        /* Original VU0 copy of the effect anchor. */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(dest)
        }
    }
    FUN_002499a0((u8 *)&delta, &effect->anchor, owner, params, 30.0f);
    {
        EffectVector *position = &effect->position;
        const EffectVector *offset = &delta;
        /* Original VU0 application of the effect offset. */
        asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(offset)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
        }
    }
    effect->time_limit = *(f32 *)(params + 0xCC);
    effect->elapsed = 0.0f;
    root = FUN_0020b020(mode, *(s16 *)(params + 0x58), *(s16 *)(params + 0x5E));
    if (mode)
        flags = 0x04000020u;
    else
        flags = 0x04000010u;
    effect->resource = create_ordered_resource_record_with_children(root, flags, 0);
    FUN_00209b50((EffectRecord *)effect->resource, &effect->position.qword, 0);
    if (*(s32 *)(owner + 0xB9C) == 0x2A)
        configure_character_animation_event(owner, mode + 2, 0x2E);
}
