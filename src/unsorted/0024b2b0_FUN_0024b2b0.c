#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vector_math.h"

typedef union SetupVec {
    u128 align;
    f32 lane[4];
} SetupVec;

typedef struct ThresholdEffectSetup {
    f32 timer;
    volatile s16 flags;
    s16 duration;
    u8 *actor;
    u8 *params;
    SetupVec anchor;
    SetupVec position;
    SetupVec velocity;
    SetupVec rotation;
    u32 goal;
    OrderedResourceRecord *record;
    u32 reserved58;
    f32 selection;
} ThresholdEffectSetup;

extern u8 *D_0046FE54;
extern u8 *D_00470570;
extern s8 D_004703F4;
extern u32 advance_pseudorandom_state(s32);
extern void FUN_0020d400(SetupVec *, const void *, u32);
extern void FUN_002499a0(u8 *, const SetupVec *, u8 *, u8 *, f32);
extern OrderedResourceDescriptorRoot *FUN_0020b020(s32, s32, s32);
extern void motion_float_angles_to_quaternion(f32 *, f32, f32, f32);

void FUN_0024b2b0(ThresholdEffectSetup *effect)
{
    u8 *params;
    u8 *actor;
    s32 mode;
    u8 *shared;
    f32 scale;
    f32 selection;
    OrderedResourceDescriptorRoot *root;

    actor = effect->actor;
    shared = D_0046FE54;
    params = effect->params;
    mode = *(s32 *)(actor + 0x1350);
    effect->goal = *(u32 *)(shared + 0x10);
    FUN_0020d400(&effect->anchor, actor, *(u32 *)(params + 0x2C));
    {
        SetupVec *to = &effect->position;
        const SetupVec *from = &effect->anchor;
        /* Original VU0 anchor copy to the effect position. */
        asm volatile {
            lqc2 vf1, 0(from)
            sqc2 vf1, 0(to)
        }
    }
    FUN_002499a0((u8 *)&effect->velocity, &effect->anchor, actor, params, 30.0f);
    effect->velocity.lane[1] += 0.5f;
    normalize_vector3_in_place(effect->velocity.lane);
    if (D_00470570)
        scale = *(f32 *)(D_00470570 + 0x88F0);
    else if (D_004703F4 != 3)
        scale = 1.0f;
    else
        scale = 1.2f;
    scale_vector4(*(f32 *)(params + 0x28) * scale,
                  effect->velocity.lane, effect->velocity.lane);

    effect->flags &= ~0x1000;
    effect->flags &= ~0x0800;
    ((u32 *)(D_0046FE54 + 0x54))[(u32)mode] = 1u;
    effect->selection = (f32)(advance_pseudorandom_state(4) & 15u) / 15.0f;
    if (*(s32 *)(actor + 0xB9C) == 0x10) {
        selection = effect->selection;
        if (selection < 0.5f)
            root = FUN_0020b020(mode, *(s16 *)(params + 0x58), *(s16 *)(params + 0x5E));
        else if (!(selection < 0.5f) && selection < 0.75f)
            root = FUN_0020b020(mode, *(s16 *)(params + 0x30), *(s16 *)(params + 0x36));
        else {
            selection = effect->selection;
            if (!(selection < 0.75f) && selection < 0.9f)
                root = FUN_0020b020(mode, *(s16 *)(params + 0x64), *(s16 *)(params + 0x6A));
            else
                root = FUN_0020b020(mode, *(s16 *)(params + 0x8E), *(s16 *)(params + 0x96));
        }
    } else {
        selection = effect->selection;
        if (selection < 0.25f)
            root = FUN_0020b020(mode, *(s16 *)(params + 0x58), *(s16 *)(params + 0x5E));
        else if (!(selection < 0.25f) && selection < 0.5f)
            root = FUN_0020b020(mode, *(s16 *)(params + 0x30), *(s16 *)(params + 0x36));
        else {
            selection = effect->selection;
            if (!(selection < 0.5f) && selection < 0.75f)
                root = FUN_0020b020(mode, *(s16 *)(params + 0x64), *(s16 *)(params + 0x6A));
            else
                root = FUN_0020b020(mode, *(s16 *)(params + 0x8E), *(s16 *)(params + 0x96));
        }
    }

    effect->record = create_ordered_resource_record_with_children(root,
                    mode ? 0x04000020u : 0x04000010u, 0);
    motion_float_angles_to_quaternion(effect->rotation.lane, 0.0f,
        (3.1415927f * (f32)*(s16 *)(actor + 0x17A4)) / 32768.0f, 0.0f);
}
