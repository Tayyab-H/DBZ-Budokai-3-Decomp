#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vector_math.h"

typedef union {
    u128 alignment;
    f32 f[4];
} RibbonVector;

typedef struct RibbonNode RibbonNode;
struct RibbonNode {
    RibbonNode *next;
    RibbonNode *previous;
    f32 age;
    u32 flags;
    RibbonVector position;
    RibbonVector velocity;
    RibbonVector attr_start;
    RibbonVector attr_end;
    f32 uv[4];
    f32 length;
    f32 width_start;
    f32 width_end;
};

extern u32 D_0046FD18;
extern const u8 *D_0047064C;
extern const u64 D_0044B7D0[];
extern const RibbonVector D_0051D9B0[];
extern void queue_zbuf_register_update(s32, s32);
extern s32 update_render_state_token_pair(u32, u32);
extern void set_render_dispatch_mode(s32);
extern void flush_render_packet_batch(void);
extern void emit_render_packet_state(s32);
extern void FUN_00134690(s32, u32, s32, u32, u64, s32);
extern void FUN_00135d40(const RibbonVector *, const void *, const RibbonVector *);
extern void FUN_00135e20(const RibbonVector *, const void *, const RibbonVector *, const void *);

void FUN_002048b0(DescriptorProcessingRecord *record)
{
    struct {
        RibbonVector line_offset, line_position, line_delta, line_perp, line_direction;
        RibbonVector scaled_end, scaled_start, quad_offset, quad_position, quad_perp, quad_delta, quad_direction;
        RibbonVector tex0, tex1, tex2, tex3;
        RibbonVector end0, end1, end2, end3;
    } frame;
    const RibbonNode *sentinel;
    u64 token;
    const void *end_attr;
    RibbonNode *node;
    u32 previous_token;
    const RibbonVector *camera;
    s32 count;
    s32 begin_batch;
    u32 mode;
    const void *render_context;
    u32 texture;

    sentinel = (const RibbonNode *)&record->link_list_head_44;
    token = 0;
    count = 0;
    begin_batch = 1;
    render_context = record->descriptor_14;
    node = (RibbonNode *)(uintptr_t)record->link_list_anchor_3c;
    previous_token = D_0046FD18;
    mode = 0x12;

    if (((const OrderedResourceDescriptor *)render_context)->config_flags_08 & 1u) {
        u32 index = *(const u32 *)((const u8 *)render_context + 0xC0);
        mode |= 0x800u;
        token = D_0044B7D0[index];
    }
    if (((const OrderedResourceDescriptor *)render_context)->config_flags_08 & 2u)
        mode |= 0x1000u;
    queue_zbuf_register_update(0, (((const OrderedResourceDescriptor *)render_context)->config_flags_08 & 0x02000000u) ? 1 : 0);
    if (!(((const OrderedResourceDescriptor *)render_context)->config_flags_08 & 0x01000000u))
        update_render_state_token_pair(0, (D_0046FD18 & 0xFFF9FFFFu) | 0x20000u);
    set_render_dispatch_mode(1);

    if (((const OrderedResourceDescriptor *)render_context)->config_flags_08 & 0x1000u) {
        texture = *(const u32 *)((const u8 *)render_context + 0xC4);
        mode |= 0x24u;
        goto quad_test;
        do {
        if (!(node->flags & 1u)) {
            const u8 *modulation = D_0047064C;
            camera = D_0051D9B0;
            if (modulation != 0) {
            {
                RibbonVector *out = &frame.scaled_start;
                const RibbonVector *right = (const RibbonVector *)modulation;
                const RibbonVector *left = &node->attr_start;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vmul.xyzw vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
                render_context = &frame.scaled_start;
            {
                const RibbonVector *right = (const RibbonVector *)D_0047064C;
                RibbonVector *out = &frame.scaled_end;
                const RibbonVector *left = &node->attr_end;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vmul.xyzw vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
                end_attr = &frame.scaled_end;
            } else {
                render_context = &node->attr_start;
                end_attr = &node->attr_end;
            }
            normalize_xyz_copy_and_return_length(frame.quad_direction.f, node->velocity.f);
            {
                RibbonVector *dst = &frame.quad_position;
                const RibbonVector *src = &node->position;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(src)
                    sqc2 vf1, 0(dst)
                }
            }
            scale_vector4(node->length, frame.quad_offset.f, frame.quad_direction.f);
            {
                RibbonVector *left = &frame.quad_offset;
                const RibbonVector *right = &node->position;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(left)
                }
            }
            {
                RibbonVector *out = &frame.quad_delta;
                const RibbonVector *right = camera;
                const RibbonVector *left = &frame.quad_position;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                RibbonVector *out = &frame.quad_perp;
                const RibbonVector *left = &frame.quad_direction;
                const RibbonVector *right = &frame.quad_delta;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vopmula.xyz acc, vf1, vf2
                    vopmsub.xyz vf1, vf2, vf1
                    sqc2 vf1, 0(out)
                }
            }
            normalize_vector3_in_place(frame.quad_perp.f);
            scale_vector4(node->width_end, frame.quad_direction.f, frame.quad_perp.f);
            {
                RibbonVector *out = &frame.end0;
                const RibbonVector *left = &frame.quad_offset;
                const RibbonVector *right = &frame.quad_direction;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                RibbonVector *out = &frame.end1;
                const RibbonVector *left = &frame.quad_offset;
                const RibbonVector *right = &frame.quad_direction;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            scale_vector4(node->width_start, frame.quad_direction.f, frame.quad_perp.f);
            {
                RibbonVector *out = &frame.end2;
                const RibbonVector *left = &frame.quad_position;
                const RibbonVector *right = &frame.quad_direction;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                RibbonVector *out = &frame.end3;
                const RibbonVector *left = &frame.quad_position;
                const RibbonVector *right = &frame.quad_direction;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            frame.tex0.f[0] = node->uv[0];
            frame.tex0.f[1] = node->uv[1];
            frame.tex0.f[2] = 1.0f;
            frame.tex0.f[3] = 1.0f;
            frame.tex1.f[0] = node->uv[2];
            frame.tex1.f[1] = node->uv[1];
            frame.tex1.f[2] = 1.0f;
            frame.tex1.f[3] = 1.0f;
            frame.tex2.f[0] = node->uv[0];
            frame.tex2.f[1] = node->uv[3];
            frame.tex2.f[2] = 1.0f;
            frame.tex2.f[3] = 1.0f;
            frame.tex3.f[0] = node->uv[2];
            frame.tex3.f[1] = node->uv[3];
            frame.tex3.f[2] = 1.0f;
            frame.tex3.f[3] = 1.0f;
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
            FUN_00135d40(&frame.end0, end_attr, &frame.tex0);
            FUN_00135d40(&frame.end1, end_attr, &frame.tex1);
            FUN_00135d40(&frame.end2, render_context, &frame.tex2);
            FUN_00135d40(&frame.end3, render_context, &frame.tex3);
            count++;
        }
        node = node->next;
quad_test:
            ;
        } while (node != sentinel);
        goto draw_done;
    }
    {
        goto line_test;
line_draw:
        if (!(node->flags & 1u)) {
            const RibbonVector *line_camera = D_0051D9B0;
            render_context = &node->attr_start;
            end_attr = &node->attr_end;
            normalize_xyz_copy_and_return_length(frame.line_direction.f, node->velocity.f);
            {
                RibbonVector *dst = &frame.line_position;
                const RibbonVector *src = &node->position;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(src)
                    sqc2 vf1, 0(dst)
                }
            }
            scale_vector4(node->length, frame.line_offset.f, frame.line_direction.f);
            {
                RibbonVector *left = &frame.line_offset;
                const RibbonVector *right = &node->position;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(left)
                }
            }
            {
                RibbonVector *out = &frame.line_delta;
                const RibbonVector *right = line_camera;
                const RibbonVector *left = &frame.line_position;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                RibbonVector *out = &frame.line_perp;
                const RibbonVector *left = &frame.line_direction;
                const RibbonVector *right = &frame.line_delta;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vopmula.xyz acc, vf1, vf2
                    vopmsub.xyz vf1, vf2, vf1
                    sqc2 vf1, 0(out)
                }
            }
            scale_normalize_xyz_copy_and_return_length(node->width_end, frame.line_direction.f, frame.line_perp.f);
            {
                RibbonVector *out = &frame.end0;
                const RibbonVector *left = &frame.line_offset;
                const RibbonVector *right = &frame.line_direction;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                RibbonVector *out = &frame.end1;
                const RibbonVector *left = &frame.line_offset;
                const RibbonVector *right = &frame.line_direction;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            scale_normalize_xyz_copy_and_return_length(node->width_start, frame.line_direction.f, frame.line_perp.f);
            {
                RibbonVector *out = &frame.end2;
                const RibbonVector *left = &frame.line_position;
                const RibbonVector *right = &frame.line_direction;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                RibbonVector *out = &frame.end3;
                const RibbonVector *left = &frame.line_position;
                const RibbonVector *right = &frame.line_direction;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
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
            FUN_00135e20(&frame.end0, end_attr, &frame.end1, end_attr);
            FUN_00135e20(&frame.end2, render_context, &frame.end3, render_context);
            count++;
        }
        node = node->next;
line_test:
        if (node != sentinel)
            goto line_draw;
    }

draw_done:
    flush_render_packet_batch();
    set_render_dispatch_mode(0);
    update_render_state_token_pair(0, previous_token);
}
