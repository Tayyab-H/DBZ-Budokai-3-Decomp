#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vector_math.h"
#include "character_health_delta.h"

typedef union EffectVector {
    u128 alignment;
    f32 lanes[4];
} EffectVector;

typedef struct QuaternionWorkspace {
    EffectVector unit;
    EffectVector reference;
    EffectVector quaternion;
    EffectVector offset;
} QuaternionWorkspace;

typedef struct EffectSetup {
    f32 timer;
    u32 flags;
    u8 *owner;
    u8 *params;
    EffectVector original_position;
    EffectVector position;
    EffectVector velocity;
    u32 goal_word;
    u32 reserved44;
    OrderedResourceRecord *first_resource;
    OrderedResourceRecord *second_resource;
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
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void FUN_00209850(void *, s32);

void FUN_0024c2c0(u8 *entry)
{
    EffectSetup *effect = (EffectSetup *)entry;
    u8 *params;
    u8 *owner = effect->owner;
    s32 mode;
    f32 multiplier;
    OrderedResourceDescriptorRoot *root;
    u32 resource_flags;
    QuaternionWorkspace work;

    params = effect->params;
    mode = *(s32 *)(owner + 0x1350);
    effect->goal_word = *(u32 *)(D_0046FE54 + 0x10);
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
    scale_normalize_xyz_copy_and_return_length(*(f32 *)(params + 0x1C),
        work.offset.lanes, effect->velocity.lanes);
    {
        EffectVector *pos = &effect->original_position;
        const EffectVector *offset = &work.offset;
        /* Original VU0 adjustment of the anchor. */
        asm volatile {
            lqc2 vf1, 0(pos)
            lqc2 vf2, 0(offset)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(pos)
        }
    }
    {
        EffectVector *pos = &effect->position;
        const EffectVector *offset = &work.offset;
        /* Original VU0 adjustment of the effect position. */
        asm volatile {
            lqc2 vf1, 0(pos)
            lqc2 vf2, 0(offset)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(pos)
        }
    }
    (void)apply_character_health_delta(owner, 0x28, 0x844u);
    root = FUN_0020b020(mode, *(s16 *)(params + 0x58), *(s16 *)(params + 0x5E));
    if (mode)
        resource_flags = 0x04000020u;
    else
        resource_flags = 0x04000010u;
    effect->first_resource = create_ordered_resource_record_with_children(root, resource_flags, 0);

    root = FUN_0020b020(mode, *(s16 *)(params + 0x64), *(s16 *)(params + 0x6A));
    if (mode)
        resource_flags = 0x04000020u;
    else
        resource_flags = 0x04000010u;
    effect->second_resource = create_ordered_resource_record_with_children(root, resource_flags, 0);

    work.reference.lanes[1] = 1.0f;
    work.reference.lanes[3] = 1.0f;
    work.reference.lanes[0] = 0.0f;
    work.reference.lanes[2] = 0.0f;
    normalize_xyz_copy_and_return_length(work.unit.lanes, effect->velocity.lanes);
    {
        EffectVector *vector = &work.unit;
        /* Original VU0 reversal of the normalized motion vector. */
        asm volatile {
            lqc2 vf1, 0(vector)
            vsub.xyz vf1, vf0, vf1
            sqc2 vf1, 0(vector)
        }
    }
    build_half_angle_quaternion(work.quaternion.lanes, work.reference.lanes, work.unit.lanes);
    FUN_00209850(effect->first_resource, (s32)(u32)&work.quaternion);
    FUN_00209b50((EffectRecord *)effect->second_resource, &effect->position.alignment, 0);
    FUN_00209850(effect->second_resource, (s32)(u32)&work.quaternion);
}
