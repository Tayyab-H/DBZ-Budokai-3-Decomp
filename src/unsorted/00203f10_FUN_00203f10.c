#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "motion_object.h"
#include "vector_math.h"

typedef union AlignedVector {
    u128 alignment;
    f32 v[4];
    MotionVector4 vector;
    MotionQuaternion quaternion;
} AlignedVector;

typedef struct NodeLink {
    struct NodeLink *next;
    struct NodeLink *previous;
} NodeLink;

/* This variant reserves +30/+40 for orientation and angular motion. */
typedef struct MovingNode {
    NodeLink links;
    f32 age;
    u32 flags;
    AlignedVector position;
    AlignedVector velocity;
    AlignedVector orientation;
    f32 axis[3];
    f32 angular_velocity;
    AlignedVector interpolated;
    f32 uv[4];
    f32 size;
    f32 size_lerp;
    f32 frame_time;
    s32 frame_index;
} MovingNode;

typedef struct NativeFrameHeader {
    u32 unknown;
    s32 count;
} NativeFrameHeader;

typedef struct NativeFrame {
    f32 duration;
    f32 uv[4];
} NativeFrame;

typedef char MovingNodeLayout[
    offsetof(MovingNode, position) == 0x10 &&
    offsetof(MovingNode, orientation) == 0x30 &&
    offsetof(MovingNode, axis) == 0x40 &&
    offsetof(MovingNode, angular_velocity) == 0x4c &&
    offsetof(MovingNode, interpolated) == 0x50 &&
    offsetof(MovingNode, uv) == 0x60 &&
    offsetof(MovingNode, size_lerp) == 0x74 &&
    offsetof(MovingNode, frame_index) == 0x7c &&
    sizeof(MovingNode) == 0x80 &&
    sizeof(NativeFrame) == 0x14 ? 1 : -1];

extern f32 D_0051D9A8[];
extern f32 D_0051D9AC[];
extern s32 D_0047066C;
extern void *D_00526440[2048];
extern void multiply_quaternion_xyzw(f32 *, const f32 *, const f32 *);

s32 FUN_00203f10(DescriptorProcessingRecord *record)
{
    OrderedResourceDescriptor *desc = record->descriptor_14;
    MovingNode *node = (MovingNode *)(uintptr_t)record->link_list_anchor_3c;
    const NodeLink *sentinel = (const NodeLink *)&record->link_list_head_44;
    struct {
        AlignedVector delta_rotation;
        AlignedVector displacement;
    } work;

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
            scale_vector4(*D_0051D9AC, work.displacement.v, node->velocity.v);
            {
                AlignedVector *position = &node->position;
                const AlignedVector *delta = &work.displacement;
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
                    motion_axis_angle_to_quaternion(node->angular_velocity * *D_0051D9AC,
                        &work.delta_rotation.quaternion, (const MotionVector4 *)node->axis);
                    multiply_quaternion_xyzw(node->orientation.v, node->orientation.v, work.delta_rotation.v);
                }
                if ((desc->config_flags_08 & 8u) != 0) {
                    node->size_lerp = desc->size_scale_68 * (1.0f - ratio) +
                                      desc->size_scale_target_6c * ratio;
                }
                if ((desc->config_flags_08 & 0x10u) != 0) {
                    AlignedVector *destination = &node->interpolated;
                    const f32 *start = desc->initial_colour_80;
                    const f32 *end = (const f32 *)((const u8 *)desc + 0x90);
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
                if ((desc->config_flags_08 & 0x8000u) != 0) {
                    const NativeFrameHeader *frames = (const NativeFrameHeader *)((const u8 *)desc + 0xC0);
                    const NativeFrame *frame;
                    if ((node->flags & 2u) == 0) {
                        f32 frame_duration;
                        f32 frame_time;
                        node->frame_time += *D_0051D9A8;
                        frame = (const NativeFrame *)((const NativeFrame *)((const u8 *)frames + 8) + node->frame_index);
                        frame_time = node->frame_time;
                        frame_duration = frame->duration;
                        if (!(frame_time < frame_duration)) {
                            s32 count;
                            node->frame_time = 0.0f;
                            ++node->frame_index;
                            if (node->frame_index == frames->count) {
                                count = frames->count;
                                if ((desc->config_flags_08 & 0x10000u) != 0) {
                                    node->frame_index = 0;
                                } else {
                                    node->frame_index = count - 1;
                                    node->flags |= 2u;
                                }
                            }
                        }
                    }
                    frame = (const NativeFrame *)((const u8 *)frames + node->frame_index * 0x14 + 8);
                    node->uv[0] = frame->uv[0];
                    node->uv[1] = frame->uv[1];
                    node->uv[2] = frame->uv[2];
                    node->uv[3] = frame->uv[3];
                    if ((node->flags & 8u) != 0) {
                        f32 swap = node->uv[0];
                        node->uv[0] = node->uv[2];
                        node->uv[2] = swap;
                    }
                    if ((node->flags & 0x10u) != 0) {
                        f32 swap = node->uv[1];
                        node->uv[1] = node->uv[3];
                        node->uv[3] = swap;
                    }
                } else if ((desc->config_flags_08 & 0x4000u) != 0) {
                    f32 u = desc->uv_scroll_u_b8 * *D_0051D9AC;
                    f32 v = desc->uv_scroll_v_bc * *D_0051D9AC;
                    if ((node->flags & 8u) != 0) {
                        u = -u;
                    }
                    if ((node->flags & 0x10u) != 0) {
                        v = -v;
                    }
                    node->uv[0] += u;
                    node->uv[1] += v;
                    node->uv[2] += u;
                    node->uv[3] += v;
                }
            }
        }
    }
    node = (MovingNode *)node->links.next;
test:
    if ((const NodeLink *)node != sentinel) {
        goto advance;
    }
    return 0;
}
