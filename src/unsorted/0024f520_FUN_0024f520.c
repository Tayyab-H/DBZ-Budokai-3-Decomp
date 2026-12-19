#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vector_math.h"

typedef union EffectVector {
    u128 alignment;
    f32 lanes[4];
} EffectVector;

typedef struct EffectSetup {
    f32 timer;
    u32 flags;
    u8 *owner;
    u8 *params;
    EffectVector original_position;
    EffectVector position;
    EffectVector velocity;
    EffectVector rotation;
    u32 goal_word;
    OrderedResourceRecord *volatile resource;
} EffectSetup;

extern u8 *D_0046FE54;
extern u8 *D_00470570;
extern s8 D_004703F4;
extern void FUN_0020d400(EffectVector *, const void *, u32);
extern void FUN_002499a0(u8 *, const EffectVector *, u8 *, u8 *, f32);
extern void FUN_00249100(EffectVector *, const EffectVector *, u8 *, u8 *, f32);
extern OrderedResourceDescriptorRoot *FUN_0020b020(s32, s32, s32);
typedef struct EffectRecord EffectRecord;
extern void FUN_00209b50(EffectRecord *, const u128 *, s32);

/* Setup callback at index 3 of the script effect table. */
void FUN_0024f520(u8 *entry)
{
    EffectSetup *effect = (EffectSetup *)entry;
    u8 *params;
    u8 *owner = effect->owner;
    u8 *globals = D_0046FE54;
    s32 mode;
    f32 multiplier;
    OrderedResourceDescriptorRoot *root;
    u32 resource_flags;

    params = effect->params;
    mode = *(s32 *)(owner + 0x1350);
    effect->goal_word = *(u32 *)(globals + 0x10);
    FUN_0020d400(&effect->original_position, owner, *(u32 *)(params + 0x2C));
    {
        EffectVector *dest = &effect->position;
        EffectVector *source = &effect->original_position;
        /* Original VU0 copy of the anchor position. */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(dest)
        }
    }
    FUN_002499a0((u8 *)&effect->velocity, &effect->original_position, owner, params, 30.0f);
    if (D_00470570) {
        multiplier = *(f32 *)(D_00470570 + 0x88F0);
    } else {
        if (D_004703F4 != 3)
            multiplier = 1.0f;
        else
            multiplier = 1.2f;
    }
    scale_vector4(*(f32 *)(params + 0x28) * multiplier,
        effect->velocity.lanes, effect->velocity.lanes);
    root = FUN_0020b020(mode, *(s16 *)(params + 0x58), *(s16 *)(params + 0x5E));
    if (mode)
        resource_flags = 0x04000020u;
    else
        resource_flags = 0x04000010u;
    effect->resource = create_ordered_resource_record_with_children(root, resource_flags, 0);
    if (effect->resource != 0) {
        if (*(s32 *)(owner + 0x1CFC) == 0x1B || *(s32 *)(owner + 0xB9C) == 0x20)
            FUN_00249100(&effect->rotation, &effect->original_position, owner, params, 30.0f);
        FUN_00209b50((EffectRecord *)effect->resource, &effect->position.alignment, 0);
    }
}
