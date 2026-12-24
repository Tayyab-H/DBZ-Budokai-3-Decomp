#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "motion_object.h"

typedef union EmitVector {
    u128 alignment;
    f32 lane[4];
    u32 bits[4];
} EmitVector;

typedef struct EmitDescription {
    u8 prefix[0x50];
    f32 lifetime;
    u8 unknown_54[8];
    f32 offset_base;
    f32 offset_variation;
    u8 unknown_64[4];
    f32 velocity_base;
    f32 velocity_variation;
    u8 unknown_70[4];
    f32 child_limit;
    f32 emit_rate;
    f32 lateral_range;
    f32 depth_range;
} EmitDescription;

typedef struct EmitRuntime {
    u8 link_prefix[8];
    f32 elapsed;
    u32 flags;
    EmitVector position;
    EmitVector velocity;
    MotionQuaternion orientation;
} EmitRuntime;

typedef struct EmitFrame {
    EmitVector direction;
    EmitVector velocity;
    EmitVector offset;
    OrderedResourceRegistrationContext registration;
    EmitVector motion;
} EmitFrame;

typedef struct EmitLinks {
    struct EmitLinks *next;
    struct EmitLinks *previous;
} EmitLinks;

typedef struct EmitDispatch {
    void (*initialize)(OrderedResourceRegistrationContext *);
    u32 other[3];
} EmitDispatch;

typedef char EmitFrameLayout[(offsetof(EmitFrame, registration) == 0x30 &&
    offsetof(EmitFrame, motion) == 0x50 && sizeof(EmitFrame) == 0x60) ? 1 : -1];
typedef char EmitLayout[(offsetof(EmitDescription,depth_range) == 0x80 &&
    offsetof(EmitRuntime,orientation) == 0x30 && sizeof(EmitDispatch)==0x10) ? 1 : -1];

extern f32 D_0051D9A8[], D_0051D9AC[];
extern s32 D_00470668;
extern DescriptorRuntimeInstance *D_00526440[2048];
extern EmitDispatch D_0044B860[];
extern u32 advance_pseudorandom_state(s32);
extern void scale_vector4(f32, f32 *, const f32 *);
extern f32 D_003F0800[];

s32 FUN_002072d0(DescriptorProcessingRecord *record)
{
    EmitFrame frame;
    EmitDescription *description;
    EmitRuntime *runtime = (EmitRuntime *)record->link_node_20;
    DescriptorProcessingRecord *child;
    DescriptorProcessingRecord *sentinel;
    f32 depth_draw, normalized_depth, depth_range;
    f32 elapsed, lifetime;
    description = (EmitDescription *)record->descriptor_14;
    elapsed = runtime->elapsed + *D_0051D9A8;
    runtime->elapsed = elapsed;
    if (elapsed <= 0.0f)
        return 0;
    lifetime = description->lifetime;
    if (lifetime != -1.0f && !(elapsed < lifetime))
        return 1;

    scale_vector4(*D_0051D9AC, frame.motion.lane, runtime->velocity.lane);
    {
        EmitVector *position = &runtime->position;
        EmitVector *motion = &frame.motion;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(motion)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
        }
    }
    child = (DescriptorProcessingRecord *)(uintptr_t)record->component_list_anchor_28;
    sentinel = (DescriptorProcessingRecord *)&record->component_list_head_30;
    goto test_child;
update_child:
    *(f32 *)&child->opaque_24 += description->emit_rate * *D_0051D9A8;
    goto test_emit;
emit:
    {
        f32 limit;
        f32 lateral, rndx;
        f32 fraction;
        u32 kind;

        *(f32 *)&child->opaque_24 -= 1.0f;
        limit = description->child_limit;
        if (limit == -1.0f || !((f32)child->link_list_count_4c < limit))
            goto test_emit;
        frame.direction.lane[0] = 0.0f;
        frame.direction.lane[1] = 1.0f;
        frame.direction.lane[2] = 0.0f;
        frame.direction.lane[3] = 1.0f;

        rndx = (f32)(advance_pseudorandom_state(8) & 255u);
        lateral = description->lateral_range * (rndx / 255.0f) - 0.5f * description->lateral_range;
        depth_draw = (f32)(advance_pseudorandom_state(8) & 255u);
        depth_range = description->depth_range;
        normalized_depth = 255.0f;
        normalized_depth = depth_draw / normalized_depth;
        frame.offset.lane[1] = 0.0f;
        frame.offset.lane[2] = depth_range * normalized_depth - 0.5f * depth_range;
        frame.offset.lane[3] = 1.0f;
        frame.offset.lane[0] = lateral;
        save_vu_matrix_and_load_optional(D_003F0800);
        write_motion_matrix_from_quaternion(0, &runtime->orientation, 0);
        {
            EmitVector *transformed = &frame.offset;
            EmitVector *direction = &frame.offset;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(direction)
                vmulax.xyzw ACC, vf28, vf1x
                vmadday.xyzw ACC, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(transformed)
            }
        }
        {
            EmitVector *transformed = &frame.direction;
            EmitVector *direction = &frame.direction;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(direction)
                vmulax.xyzw ACC, vf28, vf1x
                vmadday.xyzw ACC, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(transformed)
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
        }
        fraction = (f32)(advance_pseudorandom_state(8) & 255u) / 255.0f;
        scale_vector4(description->offset_base + description->offset_variation * fraction,
            frame.velocity.lane, frame.direction.lane);
        {
            EmitVector *position = &frame.offset;
            EmitVector *motion = &frame.velocity;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                lqc2 vf2, 0(motion)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(position)
            }
        }
        fraction = (f32)(advance_pseudorandom_state(8) & 255u) / 255.0f;
        scale_vector4(description->velocity_base + description->velocity_variation * fraction,
            frame.velocity.lane, frame.direction.lane);

        frame.registration.resource_parent = (OrderedResourceRecord *)record->owner_10;
        frame.registration.output_record_04 = child;
        frame.registration.descriptor = child->descriptor_14;
        frame.registration.input_vector_18 = runtime->position.lane;
        frame.registration.input_vector_1c = runtime->velocity.lane;
        frame.registration.input_vector_10 = frame.offset.lane;
        frame.registration.input_vector_14 = frame.velocity.lane;

        kind = child->descriptor_14->kind_flags_04 & 0xffff0000u;
        switch (kind) {
        case 0x10000u: {
            DescriptorProcessingRecord *created = process_ordered_resource_descriptor_kind_0x10000(&frame.registration);
            DescriptorProcessingRecord *tail_owner;
            EmitLinks *links = (EmitLinks *)created;
            created->opaque_18 = (u32)(uintptr_t)frame.registration.output_record_04;
            tail_owner = frame.registration.output_record_04;
            links->previous = (EmitLinks *)(uintptr_t)tail_owner->link_list_tail_48;
            links->next = ((EmitLinks *)(uintptr_t)tail_owner->link_list_tail_48)->next;
            ((EmitLinks *)(uintptr_t)tail_owner->link_list_tail_48)->next = links;
            tail_owner->link_list_tail_48 = (u32)(uintptr_t)links;
            ++tail_owner->link_list_count_4c;
            frame.registration.output_record_04 = created;
            frame.registration.descriptor = created->descriptor_14;
            frame.registration.output_instance_0c = created->link_node_20;            break;
        }
        case 0x20000u: {
            DescriptorRuntimeInstance *instance;
            DescriptorProcessingRecord *tail_owner;
            EmitLinks *links;
            instance = D_00526440[D_00470668];
            D_00470668++;
            if (D_00470668 >= 0x800)
                D_00470668 = 0;
            tail_owner = frame.registration.output_record_04;
            links = (EmitLinks *)instance;
            links->previous = (EmitLinks *)(uintptr_t)tail_owner->link_list_tail_48;
            links->next = ((EmitLinks *)(uintptr_t)tail_owner->link_list_tail_48)->next;
            ((EmitLinks *)(uintptr_t)tail_owner->link_list_tail_48)->next = links;
            tail_owner->link_list_tail_48 = (u32)(uintptr_t)links;
            ++tail_owner->link_list_count_4c;
            frame.registration.output_instance_0c = instance;
            D_0044B860[(u16)frame.registration.descriptor->kind_flags_04].initialize(&frame.registration);

            break;
        }
        }
    }
test_emit:
    if (!(*(f32 *)&child->opaque_24 < 1.0f))
        goto emit;
    child = *(DescriptorProcessingRecord **)child;
test_child:
    if (child != sentinel)
        goto update_child;
    return 0;
}
