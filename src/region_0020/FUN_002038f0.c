#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "motion_object.h"

typedef union {
    u128 alignment;
    struct { f32 x, y, z, w; } xyzw;
    MotionVector4 vector;
    MotionQuaternion quaternion;
} DescriptorVec;

typedef struct DescriptorDrawNode DescriptorDrawNode;
struct DescriptorDrawNode {
    DescriptorDrawNode *next;
    DescriptorDrawNode *previous;
    f32 age;
    u32 flags;
    DescriptorVec position;
    DescriptorVec velocity;
    DescriptorVec rotation;
    f32 axis[3];
    f32 angular_velocity;
    DescriptorVec colour;
    f32 uv[4];
    f32 size;
    f32 size_lerp;
    f32 frame_time;
    s32 frame_index;
};

typedef struct {
    f32 u, v;
    u32 q, w;
} DescriptorTex;

extern u32 D_0046FD18;
extern const u8 *D_0047064C;
extern const u64 D_0044B7D0[];
extern void queue_zbuf_register_update(s32, s32);
extern s32 update_render_state_token_pair(u32, u32);
extern void set_render_dispatch_mode(s32);
extern s32 push_vu_register_state(const void *);
extern void copy_vu_matrix_stack_top_or_load(const void *);
extern void discard_vu_matrix_states(u32);
extern void flush_render_packet_batch(void);
extern void emit_render_packet_state(s32);
extern void FUN_00134690(s32, u32, s32, u32, u64, s32);
extern void FUN_00135d40(const DescriptorVec *, const void *, const DescriptorTex *);
extern void FUN_00135e20(const DescriptorVec *, const void *, const DescriptorVec *, const void *);

void FUN_002038f0(DescriptorProcessingRecord *record)
{
    struct {
        DescriptorVec scaled_lines;
        DescriptorVec scaled_quad;
        DescriptorTex tex0, tex1, tex2, tex3;
        DescriptorVec corner0, corner1, corner2, corner3;
    } frame;
    const DescriptorDrawNode *sentinel;
    u64 token;
    DescriptorDrawNode *node;
    u32 previous_token;
    s32 count;
    s32 begin_batch;
    u32 mode;
    const void *render_context;
    u32 texture;

    sentinel = (const DescriptorDrawNode *)&record->link_list_head_44;
    token = 0;
    count = 0;
    begin_batch = 1;
    render_context = record->descriptor_14;
    node = (DescriptorDrawNode *)(uintptr_t)record->link_list_anchor_3c;
    previous_token = D_0046FD18;
    mode = 2;

    if (((const OrderedResourceDescriptor *)render_context)->config_flags_08 & 1u) {
        u32 index = *(const u32 *)((const u8 *)render_context + 0xA0);
        mode |= 0x800u;
        token = D_0044B7D0[index];
    }
    if (((const OrderedResourceDescriptor *)render_context)->config_flags_08 & 2u)
        mode |= 0x1000u;

    queue_zbuf_register_update(0, (((const OrderedResourceDescriptor *)render_context)->config_flags_08 & 0x02000000u) ? 1 : 0);
    if (!(((const OrderedResourceDescriptor *)render_context)->config_flags_08 & 0x01000000u))
        update_render_state_token_pair(0, (D_0046FD18 & 0xFFF9FFFFu) | 0x20000u);
    set_render_dispatch_mode(1);
    push_vu_register_state(0);

    if (((const OrderedResourceDescriptor *)render_context)->config_flags_08 & 0x1000u) {
        texture = *(const u32 *)((const u8 *)render_context + 0xA4);
        mode |= 0x24u;
        goto quad_test;
        do {
        if (!(node->flags & 1u))
        {
            f32 half;
            const u8 *modulation = D_0047064C;
            if (modulation != 0) {
                DescriptorVec *out = &frame.scaled_quad;
                const DescriptorVec *in = &node->colour;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    lqc2 vf2, 0(modulation)
                    vmul.xyzw vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
                render_context = &frame.scaled_quad;
            } else {
                render_context = &node->colour;
            }
            half = node->size * node->size_lerp;
            frame.tex0.u = node->uv[0];
            frame.tex0.v = node->uv[1];
            frame.tex0.q = 0x3F800000u;
            frame.tex0.w = 0x3F800000u;
            frame.tex1.u = node->uv[2];
            frame.tex1.v = node->uv[1];
            frame.tex1.q = 0x3F800000u;
            frame.tex1.w = 0x3F800000u;
            frame.tex2.u = node->uv[0];
            frame.tex2.v = node->uv[3];
            frame.tex2.q = 0x3F800000u;
            frame.tex2.w = 0x3F800000u;
            frame.tex3.u = node->uv[2];
            frame.tex3.v = node->uv[3];
            frame.tex3.q = 0x3F800000u;
            frame.tex3.w = 0x3F800000u;
            write_motion_matrix_from_quaternion(0, &node->rotation.quaternion, &node->position.vector);
            frame.corner0.xyzw.x = -half;
            frame.corner0.xyzw.y = half;
            frame.corner0.xyzw.z = 0.0f;
            frame.corner0.xyzw.w = 1.0f;
            frame.corner1.xyzw.x = half;
            frame.corner1.xyzw.y = half;
            frame.corner1.xyzw.z = 0.0f;
            frame.corner1.xyzw.w = 1.0f;
            frame.corner2.xyzw.x = -half;
            frame.corner2.xyzw.y = -half;
            frame.corner2.xyzw.z = 0.0f;
            frame.corner2.xyzw.w = 1.0f;
            frame.corner3.xyzw.x = half;
            frame.corner3.xyzw.y = -half;
            frame.corner3.xyzw.z = 0.0f;
            frame.corner3.xyzw.w = 1.0f;
            {
                DescriptorVec *out = &frame.corner0;
                const DescriptorVec *in = &frame.corner0;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddaz.xyzw acc, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(out)
                }
            }
            {
                DescriptorVec *out = &frame.corner1;
                const DescriptorVec *in = &frame.corner1;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddaz.xyzw acc, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(out)
                }
            }
            {
                DescriptorVec *out = &frame.corner2;
                const DescriptorVec *in = &frame.corner2;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddaz.xyzw acc, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(out)
                }
            }
            {
                DescriptorVec *out = &frame.corner3;
                const DescriptorVec *in = &frame.corner3;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddaz.xyzw acc, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(out)
                }
            }
            copy_vu_matrix_stack_top_or_load(0);
            if (count == 0x80) {
                begin_batch = 1;
                count = 0;
                flush_render_packet_batch();
                set_render_dispatch_mode(begin_batch);
            }
            if (begin_batch != 0) {
                FUN_00134690(1, mode, 0, texture, token, 0);
                texture = (u32)-1;
                begin_batch = 0;
            } else {
                emit_render_packet_state(-1);
            }
            FUN_00135d40(&frame.corner0, render_context,
                          &frame.tex0);
            FUN_00135d40(&frame.corner1, render_context,
                          &frame.tex1);
            FUN_00135d40(&frame.corner2, render_context,
                          &frame.tex2);
            FUN_00135d40(&frame.corner3, render_context,
                          &frame.tex3);
            count++;
        }
        node = node->next;
quad_test:
            ;
        } while (node != sentinel);
        goto render_done;
    }
    {
        goto line_test;
line_draw:
        if (!(node->flags & 1u))
        {
            f32 half;
            if (D_0047064C != 0) {
                const u8 *modulation = D_0047064C;
                DescriptorVec *out = &frame.scaled_lines;
                const DescriptorVec *in = &node->colour;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    lqc2 vf2, 0(modulation)
                    vmul.xyzw vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
                render_context = &frame.scaled_lines;
            } else {
                render_context = &node->colour;
            }
            half = node->size * node->size_lerp;
            write_motion_matrix_from_quaternion(0, &node->rotation.quaternion, &node->position.vector);
            frame.corner0.xyzw.x = -half;
            frame.corner0.xyzw.y = -half;
            frame.corner0.xyzw.z = 0.0f;
            frame.corner0.xyzw.w = 1.0f;
            frame.corner1.xyzw.x = half;
            frame.corner1.xyzw.y = -half;
            frame.corner1.xyzw.z = 0.0f;
            frame.corner1.xyzw.w = 1.0f;
            frame.corner2.xyzw.x = -half;
            frame.corner2.xyzw.y = half;
            frame.corner2.xyzw.z = 0.0f;
            frame.corner2.xyzw.w = 1.0f;
            frame.corner3.xyzw.x = half;
            frame.corner3.xyzw.y = half;
            frame.corner3.xyzw.z = 0.0f;
            frame.corner3.xyzw.w = 1.0f;
            {
                DescriptorVec *out = &frame.corner0;
                const DescriptorVec *in = &frame.corner0;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddaz.xyzw acc, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(out)
                }
            }
            {
                DescriptorVec *out = &frame.corner1;
                const DescriptorVec *in = &frame.corner1;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddaz.xyzw acc, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(out)
                }
            }
            {
                DescriptorVec *out = &frame.corner2;
                const DescriptorVec *in = &frame.corner2;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddaz.xyzw acc, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(out)
                }
            }
            {
                DescriptorVec *out = &frame.corner3;
                const DescriptorVec *in = &frame.corner3;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddaz.xyzw acc, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(out)
                }
            }
            copy_vu_matrix_stack_top_or_load(0);
            if (count == 0x80) {
                begin_batch = 1;
                count = 0;
                flush_render_packet_batch();
                set_render_dispatch_mode(begin_batch);
            }
            if (begin_batch != 0) {
                FUN_00134690(1, mode, 0, (u32)-1, token, 0);
                begin_batch = 0;
            } else {
                emit_render_packet_state(-1);
            }
            FUN_00135e20(&frame.corner0, render_context,
                          &frame.corner1, render_context);
            FUN_00135e20(&frame.corner2, render_context,
                          &frame.corner3, render_context);
            count++;
        }
        node = node->next;
line_test:
        if (node != sentinel)
            goto line_draw;
    }
render_done:
    discard_vu_matrix_states(1);
    flush_render_packet_batch();
    set_render_dispatch_mode(0);
    update_render_state_token_pair(0, previous_token);
}
