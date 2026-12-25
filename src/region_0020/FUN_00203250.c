#include "m2c_prelude.h"
#include "ordered_resource_record.h"

typedef union NativeVector {
    u128 alignment;
    f32 v[4];
} NativeVector;

typedef struct NodeLink {
    struct NodeLink *next;
    struct NodeLink *previous;
} NodeLink;

typedef struct RuntimeNode {
    NodeLink links;
    f32 age;
    u32 flags;
    NativeVector position;
    NativeVector velocity;
    NativeVector orientation;
    NativeVector axis;
    NativeVector first_interpolated;
    NativeVector second_interpolated;
    f32 uv_x, uv_y;
} RuntimeNode;

typedef char RuntimeNodePosition[(offsetof(RuntimeNode, position) == 0x10) ? 1 : -1];
typedef char RuntimeNodeOrientation[(offsetof(RuntimeNode, orientation) == 0x30) ? 1 : -1];
typedef char RuntimeNodeUv[(offsetof(RuntimeNode, uv_x) == 0x70) ? 1 : -1];
typedef struct MotionVector4 { f32 x, y, z, w; } MotionVector4;
typedef struct MotionQuaternion MotionQuaternion;

extern void motion_axis_angle_to_quaternion(f32, MotionQuaternion *, const MotionVector4 *);
extern void multiply_quaternion_xyzw(f32 *, const f32 *, const f32 *);

extern f32 D_0051D9A8[];
extern f32 D_0051D9AC[];
extern s32 D_0047066C;
extern void *D_00526440[2048];
void scale_vector4(f32 scale, f32 destination[4], const f32 source[4]);

s32 FUN_00203250(DescriptorProcessingRecord *record)
{
    OrderedResourceDescriptor *desc = record->descriptor_14;
    RuntimeNode *node = (RuntimeNode *)(uintptr_t)record->link_list_anchor_3c;
    const NodeLink *sentinel = (const NodeLink *)&record->link_list_head_44;

    goto test;
advance:
    {
        f32 ratio, duration;
        node->age += *D_0051D9A8;
        node->flags &= ~1u;
        duration = desc->lifetime_limit_50;
        ratio = node->age / duration;
        if (node->age <= 0.0f) {
            node->flags |= 1u;
        } else {
            NativeVector displacement;
            scale_vector4(*D_0051D9AC, displacement.v, node->velocity.v);
            {
                NativeVector *position = &node->position;
                const NativeVector *delta = &displacement;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(position)
                    lqc2 vf2, 0(delta)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(position)
                }
            }
            if (!(duration < 0.0f) && !(node->age < duration)) {
                if (record->nested_record_1c != 0) {
                    attach_nested_descriptor_runtime_instance(record, (DescriptorRuntimeInstance *)node);
                }
                node->links.previous->next = node->links.next;
                node->links.next->previous = node->links.previous;
                record->link_list_count_4c--;
                D_00526440[D_0047066C] = node;
                ++D_0047066C;
                if (D_0047066C >= 0x800) {
                    D_0047066C = 0;
                }
            } else {
                if ((desc->config_flags_08 & 4u) != 0) {
                    NativeVector delta;
                    motion_axis_angle_to_quaternion(node->axis.v[3] * *D_0051D9AC,
                                                   (MotionQuaternion *)&delta,
                                                   (const MotionVector4 *)&node->axis);
                    multiply_quaternion_xyzw(node->orientation.v,
                                             node->orientation.v, delta.v);
                }
                if ((desc->config_flags_08 & 8u) != 0) {
                    NativeVector *destination = &node->first_interpolated;
                    const f32 *start = (const f32 *)((const u8 *)desc + 0x70);
                    const f32 *end = desc->initial_colour_80;
                    u32 fraction_bits;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(start)
                        lqc2 vf2, 0(end)
                        mfc1 fraction_bits, ratio
                        nop
                        qmtc2 fraction_bits, vf3
                        vsub.xyzw vf2, vf2, vf1
                        vaddax.xyzw ACC, vf1, vf0
                        vmaddx.xyzw vf2, vf2, vf3
                        sqc2 vf2, 0(destination)
                    }
                }
                if ((desc->config_flags_08 & 0x10u) != 0) {
                    NativeVector *destination = &node->second_interpolated;
                    const f32 *start = (const f32 *)((const u8 *)desc + 0x90);
                    const f32 *end = (const f32 *)((const u8 *)desc + 0xA0);
                    u32 fraction_bits;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(start)
                        lqc2 vf2, 0(end)
                        mfc1 fraction_bits, ratio
                        nop
                        qmtc2 fraction_bits, vf3
                        vsub.xyzw vf2, vf2, vf1
                        vaddax.xyzw ACC, vf1, vf0
                        vmaddx.xyzw vf2, vf2, vf3
                        sqc2 vf2, 0(destination)
                    }
                }
                if ((desc->config_flags_08 & 0x20u) != 0) {
                    node->uv_x += *(const f32 *)((const u8 *)desc + 0xB4) * *D_0051D9AC;
                    node->uv_y += desc->uv_scroll_u_b8 * *D_0051D9AC;
                }
            }
        }
    }
    node = (RuntimeNode *)node->links.next;
test:
    if ((const NodeLink *)node != sentinel) {
        goto advance;
    }
    return 0;
}
