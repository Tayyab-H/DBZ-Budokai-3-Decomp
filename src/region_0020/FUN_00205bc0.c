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
    NativeVector interpolated;
    f32 uv[4];
    u32 unknown50;
    f32 blend;
    f32 accumulated;
    f32 frame_time;
    s32 frame_index;
} RuntimeNode;

typedef struct NativeFrameHeader {
    u32 unknown;
    s32 count;
} NativeFrameHeader;

typedef struct NativeFrame {
    f32 duration;
    f32 uv[4];
} NativeFrame;

typedef char RuntimeNodeFrameIndex[(offsetof(RuntimeNode, frame_index) == 0x60) ? 1 : -1];
typedef char RuntimeNodePosition[(offsetof(RuntimeNode, position) == 0x10) ? 1 : -1];
typedef char NativeFrameStride[(sizeof(NativeFrame) == 0x14) ? 1 : -1];

extern f32 D_0051D9A8[];
extern f32 D_0051D9AC[];
extern s32 D_0047066C;
extern void *D_00526440[2048];
void scale_vector4(f32 scale, f32 destination[4], const f32 source[4]);

s32 FUN_00205bc0(DescriptorProcessingRecord *record)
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
                    node->blend = desc->size_scale_68 * (1.0f - ratio) +
                                  desc->size_scale_target_6c * ratio;
                }
                if ((desc->config_flags_08 & 8u) != 0) {
                    if ((node->flags & 4u) != 0) {
                        node->accumulated -= *((const f32 *)((const u8 *)desc + 0x7C)) * *D_0051D9AC;
                    } else {
                        node->accumulated += *((const f32 *)((const u8 *)desc + 0x7C)) * *D_0051D9AC;
                    }
                }
                if ((desc->config_flags_08 & 0x10u) != 0) {
                    NativeVector *destination = &node->interpolated;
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
    node = (RuntimeNode *)node->links.next;
test:
    if ((const NodeLink *)node != sentinel) {
        goto advance;
    }
    return 0;
}
