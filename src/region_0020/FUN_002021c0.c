#include "m2c_prelude.h"
#include "ordered_resource_record.h"

typedef union EmissionVector {
    u128 alignment;
    f32 lane[4];
    u32 bits[4];
} EmissionVector;

typedef struct EmissionDescription {
    u32 opaque_00;
    u32 kind_04;
    u32 mode;
    u8 opaque_0c[0x44];
    f32 lifetime;
    f32 displacement;
    f32 special_displacement;
    f32 velocity;
    f32 rate;
    f32 fallback_y;
    const EmissionVector *forward;
    const EmissionVector *origin;
    u32 count;
} EmissionDescription;

typedef struct EmissionPointRows {
    u8 prefix[0x74];
    const EmissionVector *first[8];
    const EmissionVector *second[8];
} EmissionPointRows;

typedef struct EmissionFrame {
    EmissionVector second;
    EmissionVector first;
    EmissionVector side;
    EmissionVector zero;
    EmissionVector direction;
    EmissionVector velocity;
    EmissionVector forward;
    EmissionVector position;
    OrderedResourceRegistrationContext registration;
} EmissionFrame;

typedef struct EmissionDispatch {
    void (*initialize)(OrderedResourceRegistrationContext *);
    u32 other[3];
} EmissionDispatch;

typedef struct EmissionLinks {
    struct EmissionLinks *next;
    struct EmissionLinks *previous;
} EmissionLinks;

extern f32 D_0051D9A8[];
extern EmissionVector D_0051D9B0[];
extern EmissionVector D_0051D9D0[];
extern EmissionDispatch D_0044B860[];
extern DescriptorRuntimeInstance *D_00526440[2048];
extern s32 D_00470668;
u32 advance_pseudorandom_state(s32 bits);
f32 scale_normalize_xyz_copy_and_return_length(f32, const f32 *, f32 *);
void scale_vector4(f32, f32 *, const f32 *);
void normalize_vector3_in_place(f32 *);

s32 FUN_002021c0(DescriptorProcessingRecord *record)
{
    EmissionFrame frame;
    DescriptorRuntimeInstance *owner_state = record->link_node_20;
    EmissionDescription *desc = (EmissionDescription *)record->descriptor_14;
    DescriptorProcessingRecord *child;
    DescriptorProcessingRecord *sentinel;

    owner_state->lifetime_08 += *D_0051D9A8;
    if (-1.0f != desc->lifetime && !(owner_state->lifetime_08 < desc->lifetime))
        return 1;

    child = (DescriptorProcessingRecord *)(uintptr_t)record->component_list_anchor_28;
    sentinel = (DescriptorProcessingRecord *)&record->component_list_head_30;
    goto test_child;
child_loop:
    if (desc->mode == 1u) {
        if ((f32)(advance_pseudorandom_state(8) & 255u) / 255.0f <= desc->rate) {
            *(f32 *)&child->opaque_24 += 1.0f;
        }
    } else {
        *(f32 *)&child->opaque_24 += desc->rate * *D_0051D9A8;
    }
    goto test_emission;
emit:
    {
        f32 fraction;
        u32 index;
        DescriptorRuntimeInstance *instance;
        DescriptorProcessingRecord *tail_owner;

        *(f32 *)&child->opaque_24 -= 1.0f;
        fraction = (f32)(advance_pseudorandom_state(8) & 255u) / 255.0f;
        index = advance_pseudorandom_state(4) % desc->count;

        {
            EmissionVector *zero_vector = &frame.zero;
            /* VU0 macro code */
            asm volatile {
            sqc2 vf0, 0(zero_vector)
            }
        }
        {
            const EmissionVector *point = ((const EmissionVector **)((u8 *)desc + 0x74u))[index];
            EmissionVector *out = &frame.first;
            const EmissionVector *origin = desc->origin;
            /* VU0 macro code */
            asm volatile {
            lqc2 vf1, 0(point)
            lqc2 vf2, 0(origin)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
            }
        }
        {
            const EmissionVector *point = ((const EmissionVector **)((u8 *)desc + 0x94u))[index];
            EmissionVector *out = &frame.second;
            const EmissionVector *origin = desc->origin;
            /* VU0 macro code */
            asm volatile {
            lqc2 vf1, 0(point)
            lqc2 vf2, 0(origin)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
            }
        }
        if (index == 2u || index == 3u || index == 5u || index == 6u)
            frame.second.lane[1] -= 3.0f;
        {
            EmissionVector *out;
            EmissionVector *first;
            EmissionVector *second;
            u32 bits;
            first = &frame.first;
            second = &frame.second;
            out = &frame.position;
            /* VU0 macro code */
            asm volatile {
            lqc2 vf1, 0(first)
            lqc2 vf2, 0(second)
            mfc1 bits, fraction
            qmtc2 bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz ACC, vf1, vf0x
            vmaddx.xyz vf1, vf2, vf3x
            sqc2 vf1, 0(out)
            }
        }
        {
            const EmissionVector *origin;
            EmissionVector *out;
            const EmissionVector *eye;
            eye = D_0051D9B0;
            out = &frame.direction;
            origin = desc->origin;
            /* VU0 macro code */
            asm volatile {
            lqc2 vf1, 0(eye)
            lqc2 vf2, 0(origin)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
            }
        }

        fraction = (f32)(advance_pseudorandom_state(8) & 255u) / 255.0f;
        if ((index == 2u || index == 3u || index == 5u || index == 6u) && fraction <= 0.3f) {
            scale_normalize_xyz_copy_and_return_length(desc->special_displacement, frame.direction.lane, frame.direction.lane);
            {
            EmissionVector *position = &frame.position;
            EmissionVector *direction = &frame.direction;
            /* VU0 macro code */
            asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(direction)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
            }
            }
        } else {
            scale_normalize_xyz_copy_and_return_length(desc->displacement, frame.direction.lane, frame.direction.lane);
            {
            EmissionVector *position = &frame.position;
            EmissionVector *direction = &frame.direction;
            /* VU0 macro code */
            asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(direction)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
            }
            }
        }

        if (desc->mode == 0u || desc->mode == 2u) {
            if (desc->forward != 0) {
            {
            const EmissionVector *forward;
            EmissionVector *side;
            EmissionVector *direction;
            forward = desc->forward;
            direction = &frame.direction;
            side = &frame.side;
            /* VU0 macro code */
            asm volatile {
            lqc2 vf1, 0(forward)
            lqc2 vf2, 0(direction)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf1, vf2, vf1
            sqc2 vf1, 0(side)
            }
            }
            normalize_vector3_in_place(frame.side.lane);
            {
            const EmissionVector *source = desc->forward;
            EmissionVector *forward = &frame.forward;
            /* VU0 macro code */
            asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(forward)
            }
            }
            fraction = (f32)(advance_pseudorandom_state(8) & 255u) / 255.0f;
            fraction = (advance_pseudorandom_state(1) & 1u) ? fraction : -fraction;
            scale_vector4(fraction, frame.direction.lane, frame.side.lane);
            scale_vector4(3.0f, frame.forward.lane, frame.forward.lane);
            {
            EmissionVector *direction = &frame.direction;
            EmissionVector *forward = &frame.forward;
            /* VU0 macro code */
            asm volatile {
            lqc2 vf1, 0(direction)
            lqc2 vf2, 0(forward)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(direction)
            }
            }
            } else {
            fraction = (f32)(advance_pseudorandom_state(8) & 255u) / 255.0f;
            fraction = (advance_pseudorandom_state(1) & 1u) ? fraction : -fraction;
            scale_vector4(fraction, frame.direction.lane, D_0051D9D0->lane);
            frame.direction.lane[1] += desc->fallback_y;
            }
            normalize_vector3_in_place(frame.direction.lane);
        } else if (desc->mode == 1u) {
            frame.direction.bits[1] = 0x3f800000u;
            frame.direction.bits[3] = 0x3f800000u;
            frame.direction.bits[0] = 0;
            frame.direction.bits[2] = 0;
            scale_vector4(3.0f, frame.direction.lane, frame.direction.lane);
            {
            EmissionVector *position = &frame.position;
            EmissionVector *direction = &frame.direction;
            /* VU0 macro code */
            asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(direction)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
            }
            }
            {
            EmissionVector *direction = &frame.direction;
            /* VU0 macro code */
            asm volatile { sqc2 vf0, 0(direction) }
            }
        }

        scale_vector4(desc->velocity, frame.velocity.lane, frame.direction.lane);
        frame.registration.resource_parent = record->owner_10;
        frame.registration.output_record_04 = child;
        frame.registration.descriptor = child->descriptor_14;
        frame.registration.input_vector_18 = frame.zero.lane;
        frame.registration.input_vector_10 = frame.position.lane;
        frame.registration.input_vector_1c = frame.zero.lane;
        frame.registration.input_vector_14 = frame.velocity.lane;
        instance = D_00526440[D_00470668];
        ++D_00470668;
        if (D_00470668 >= 0x800)
            D_00470668 = 0;
        tail_owner = frame.registration.output_record_04;
        ((EmissionLinks *)instance)->previous = (EmissionLinks *)(uintptr_t)tail_owner->link_list_tail_48;
        ((EmissionLinks *)instance)->next = ((EmissionLinks *)(uintptr_t)tail_owner->link_list_tail_48)->next;
        ((EmissionLinks *)(uintptr_t)tail_owner->link_list_tail_48)->next = (EmissionLinks *)instance;
        tail_owner->link_list_tail_48 = (u32)(uintptr_t)instance;
        ++tail_owner->link_list_count_4c;
        frame.registration.output_instance_0c = instance;
        D_0044B860[(u16)frame.registration.descriptor->kind_flags_04].initialize(&frame.registration);
    }
test_emission:
    if (!(*(f32 *)&child->opaque_24 < 1.0f))
        goto emit;
    child = *(DescriptorProcessingRecord **)child;
test_child:
    if (child != sentinel)
        goto child_loop;
    return 0;
}

