#include "m2c_prelude.h"
#include "vector_math.h"
#include "ordered_resource_record.h"

typedef union { u128 alignment; f32 lanes[4]; } LaunchVector;
typedef struct {
    LaunchVector unit;
    LaunchVector reference;
    LaunchVector quaternion;
    LaunchVector offset;
    LaunchVector target;
} LaunchWorkspace;
typedef struct {
    u8 prefix0[0x1C];
    f32 spawn_offset;
    u8 pad20[8];
    f32 velocity;
    u32 joint;
    u8 pad30[0x28];
    s16 main_kind;
    u8 pad5a[4];
    s16 main_index;
    u8 pad60[4];
    s16 extra_kind;
    u8 pad66[4];
    s16 extra_index;
} LaunchParams;
typedef struct {
    u8 prefix[0x1350];
    s32 resource_bank;
    const u8 *motion;
} LaunchOwner;
typedef struct {
    u8 prefix[4];
    s16 flags;
    u16 reserved6;
    LaunchOwner *owner;
    const LaunchParams *params;
    LaunchVector anchor;
    LaunchVector position;
    LaunchVector velocity;
    LaunchVector goal;
    u32 goal_word;
    OrderedResourceRecord *first_resource;
    OrderedResourceRecord *second_resource;
} LaunchEffect;

extern const u8 *D_0046FE54;
extern u8 *D_0046FE4C;
extern const u8 *D_00470570;
extern s8 D_004703F4;
extern u32 advance_pseudorandom_state(s32);
extern void FUN_0020d400(void *, const void *, u32);
extern u8 *FUN_0020b020(s32, s32, s32);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void FUN_00209850(void *, s32);
typedef struct EffectRecord EffectRecord;
extern void FUN_00209b50(EffectRecord *, const u128 *, s32);

void FUN_0024d060(LaunchEffect *effect)
{
    LaunchWorkspace work;
    const LaunchParams *params;
    LaunchOwner *owner;
    s32 bank;
    f32 multiplier;
    const u8 *control;
    u8 *resource;
    u32 resource_flags;

    owner = effect->owner;
    params = effect->params;
    bank = owner->resource_bank;
    effect->goal_word = *(const u32 *)(D_0046FE54 + 0x10);
    *(s16 *)(D_0046FE4C + 0x918) = 0;
    if (effect->flags & 4) {
        LaunchVector *target = &work.target;
        const LaunchVector *source = &effect->position;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(target)
        }
    } else {
        const u8 *source = owner->motion + 0x660;
        LaunchVector *target = &work.target;
        f32 sign;
        f32 random_x, random_y, random_z;
        f32 dx, dy, dz;

        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(target)
        }
        random_x = (f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f;
        random_y = (f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f;
        random_z = (f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f;
        dx = 20.0f + 60.0f * random_x;
        dy = 20.0f + 60.0f * random_y;
        dz = 20.0f + 60.0f * random_z;
        sign = 1.0f;
        if (advance_pseudorandom_state(1) & 1u)
            sign = -sign;
        work.target.lanes[0] += sign * dx;
        if (advance_pseudorandom_state(1) & 1u)
            sign = -sign;
        work.target.lanes[1] += sign * dy;
        if (advance_pseudorandom_state(1) & 1u)
            sign = -sign;
        work.target.lanes[2] += sign * dz;
    }

    FUN_0020d400(&effect->anchor, owner, params->joint);
    {
        LaunchVector *position = &effect->position;
        const LaunchVector *source = &effect->anchor;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(position)
        }
    }
    {
        LaunchVector *velocity = &effect->velocity;
        const LaunchVector *target = &work.target;
        const LaunchVector *source = &effect->anchor;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(target)
            lqc2 vf2, 0(source)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(velocity)
        }
    }
    {
        LaunchVector *goal = &effect->goal;
        const LaunchVector *source = &work.target;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(goal)
        }
    }
    normalize_vector3_in_place(effect->velocity.lanes);
    control = D_00470570;
    if (control != 0) {
        multiplier = *(const f32 *)(control + 0x88F0);
    } else {
        if (D_004703F4 != 3)
            multiplier = 1.0f;
        else
            multiplier = 1.2f;
    }
    scale_vector4(params->velocity * multiplier, effect->velocity.lanes, effect->velocity.lanes);
    scale_normalize_xyz_copy_and_return_length(params->spawn_offset, work.offset.lanes, effect->velocity.lanes);
    {
        LaunchVector *anchor = &effect->anchor;
        const LaunchVector *offset = &work.offset;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(anchor)
            lqc2 vf2, 0(offset)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(anchor)
        }
    }
    {
        LaunchVector *position = &effect->position;
        const LaunchVector *offset = &work.offset;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(offset)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
        }
    }

    resource = FUN_0020b020(bank, params->main_kind, params->main_index);
    if (bank != 0)
        resource_flags = 0x04000020u;
    else
        resource_flags = 0x04000010u;
    effect->first_resource = create_ordered_resource_record_with_children(
        (OrderedResourceDescriptorRoot *)resource, resource_flags, 0);
    {
        s16 extra_index = params->extra_index;
        if (extra_index != 0) {
            resource = FUN_0020b020(bank, params->extra_kind, (s16)(extra_index + 0));
        if (bank != 0)
            resource_flags = 0x04000020u;
        else
            resource_flags = 0x04000010u;
        effect->second_resource = create_ordered_resource_record_with_children(
            (OrderedResourceDescriptorRoot *)resource, resource_flags, 0);
        }
    }

    work.reference.lanes[1] = 1.0f;
    work.reference.lanes[3] = 1.0f;
    work.reference.lanes[0] = 0.0f;
    work.reference.lanes[2] = 0.0f;
    normalize_xyz_copy_and_return_length(work.unit.lanes, effect->velocity.lanes);
    {
        LaunchVector *unit = &work.unit;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(unit)
            vsub.xyz vf1, vf0, vf1
            sqc2 vf1, 0(unit)
        }
    }
    build_half_angle_quaternion(work.quaternion.lanes, work.reference.lanes, work.unit.lanes);
    FUN_00209850(effect->first_resource, (s32)(u32)&work.quaternion);
    if (effect->second_resource != 0) {
        FUN_00209b50((EffectRecord *)effect->second_resource, &effect->position.alignment, 0);
        FUN_00209850(effect->second_resource, (s32)(u32)&work.quaternion);
    }
}
