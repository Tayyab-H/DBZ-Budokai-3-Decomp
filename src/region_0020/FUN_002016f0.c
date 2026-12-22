#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vector_math.h"
#include "render_vertex_packet.h"

typedef union {
    u128 align;
    f32 f[4];
    u32 word[4];
} LineVector;

typedef struct LineNode LineNode;
struct LineNode {
    LineNode *next;
    LineNode *previous;
    u32 state;
    s32 mode;
    LineVector a;
    LineVector b;
    LineVector modulation_a;
    LineVector modulation_b;
    LineVector delta;
};

typedef struct {
    u8 before_width[0x50];
    f32 width_a;
    f32 width_b;
    u8 before_texture[0x24];
    s32 texture;
} LineSettings;

extern void FUN_001363d0(s32, s32, const f32 *, s64);
extern void FUN_00136870(s32, s32, const f32 *, s32, u64, s32);
extern void emit_render_packet_state(s32);
extern void flush_render_packet_batch(void);
extern void queue_zbuf_register_update(s32, s32);
extern const u128 D_0044B8F0[];
extern u32 D_00470228;
extern s32 D_00470290, D_00470294, D_00470298;

void FUN_002016f0(DescriptorProcessingRecord *record)
{
    struct {
        u128 header;
        LineVector uv[4];
        LineVector textured[4];
        LineVector texture_offset;
        LineVector ordinary[4];
        LineVector ordinary_offset;
    } frame;
    const LineSettings *settings;
    const LineNode *node;
    const LineNode *sentinel;
    s32 mode;
    settings = (const LineSettings *)record->descriptor_14;
    sentinel = (const LineNode *)&record->link_list_head_44;
    node = (const LineNode *)(uintptr_t)record->link_list_anchor_3c;

    queue_zbuf_register_update(0, 1);
    mode = *(const s32 *)(uintptr_t)((uintptr_t)node + 0xCu);
    if (mode == 0) {
        FUN_001363d0(0, 0x812, 0, 0x44);
        goto zero_test;
        do {
            append_two_modulated_vu_render_records(node->a.f, node->modulation_a.f,
                                                  node->b.f, node->modulation_b.f);
            node = node->next;
zero_test:
            ;
        } while (node != sentinel);
        flush_render_packet_batch();
    } else if (mode == 1) {
        FUN_00136870(1, 0x812, 0, -1, 0x44, 0);
        goto ordinary_test;
        do {
            {
                LineVector *out = &frame.ordinary_offset;
                const LineVector *left = &node->b;
                const LineVector *right = &node->a;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            frame.ordinary_offset.f[0] = node->b.f[1] - node->a.f[1];
            frame.ordinary_offset.f[1] = node->a.f[0] - node->b.f[0];
            scale_normalize_xyz_copy_and_return_length(settings->width_a, frame.ordinary_offset.f, frame.ordinary_offset.f);
            {
                LineVector *out = &frame.ordinary[0];
                const LineVector *left = &node->a;
                const LineVector *right = &frame.ordinary_offset;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                LineVector *out = &frame.ordinary[1];
                const LineVector *left = &node->a;
                const LineVector *right = &frame.ordinary_offset;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            scale_normalize_xyz_copy_and_return_length(settings->width_b, frame.ordinary_offset.f, frame.ordinary_offset.f);
            {
                LineVector *out = &frame.ordinary[2];
                const LineVector *left = &node->b;
                const LineVector *right = &frame.ordinary_offset;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                LineVector *out = &frame.ordinary[3];
                const LineVector *left = &node->b;
                const LineVector *right = &frame.ordinary_offset;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            append_modulated_vu_render_record(frame.ordinary[0].f, node->modulation_a.f);
            append_modulated_vu_render_record(frame.ordinary[1].f, node->modulation_a.f);
            append_modulated_vu_render_record(frame.ordinary[2].f, node->modulation_b.f);
            append_modulated_vu_render_record(frame.ordinary[3].f, node->modulation_b.f);
            emit_render_packet_state(-1);
            node = node->next;
ordinary_test:
            ;
        } while (node != sentinel);
        flush_render_packet_batch();
    } else if (mode == 2) {
        frame.uv[0].word[0] = 0;
        frame.uv[0].word[1] = 0;
        frame.uv[0].word[2] = 0x3F800000u;
        frame.uv[0].word[3] = 0x3F800000u;
        frame.uv[1].word[0] = 0x3F800000u;
        frame.uv[1].word[1] = 0;
        frame.uv[1].word[2] = 0x3F800000u;
        frame.uv[1].word[3] = 0x3F800000u;
        frame.uv[2].word[0] = 0;
        frame.uv[2].word[1] = 0x3F800000u;
        frame.uv[2].word[2] = 0x3F800000u;
        frame.uv[2].word[3] = 0x3F800000u;
        frame.uv[3].word[0] = 0x3F800000u;
        frame.uv[3].word[1] = 0x3F800000u;
        frame.uv[3].word[2] = 0x3F800000u;
        frame.uv[3].word[3] = 0x3F800000u;
        FUN_00136870(1, 0x836, 0, settings->texture, 0x44, 0);
        goto texture_test;
        do {
            {
                LineVector *out = &frame.texture_offset;
                const LineVector *left = &node->b;
                const LineVector *right = &node->a;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            frame.texture_offset.f[0] = node->b.f[1] - node->a.f[1];
            frame.texture_offset.f[1] = node->a.f[0] - node->b.f[0];
            scale_normalize_xyz_copy_and_return_length(settings->width_a, frame.texture_offset.f, frame.texture_offset.f);
            {
                LineVector *out = &frame.textured[0];
                const LineVector *left = &node->a;
                const LineVector *right = &frame.texture_offset;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                LineVector *out = &frame.textured[1];
                const LineVector *left = &node->a;
                const LineVector *right = &frame.texture_offset;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            scale_normalize_xyz_copy_and_return_length(settings->width_b, frame.texture_offset.f, frame.texture_offset.f);
            {
                LineVector *out = &frame.textured[2];
                const LineVector *left = &node->b;
                const LineVector *right = &frame.texture_offset;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                LineVector *out = &frame.textured[3];
                const LineVector *left = &node->b;
                const LineVector *right = &frame.texture_offset;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            {
                const u128 *source = D_0044B8F0;
                u128 *destination = &frame.header;
                *destination = *source;
            }
            if (D_00470298 < 0x3E)
                goto write_vertices;
            emit_render_packet_state(-1);
write_vertices:
            ;

            {
                u32 packet;
                s32 index;
                const u128 *header;
                index = 0;
                header = &frame.header;
                goto vertex_test;
                do {
                    packet = D_00470228 - 0x10u;
                    {
                        u8 *out = (u8 *)(uintptr_t)packet;
                        const LineVector *point = &frame.textured[(u32)index];
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(point)
                            sqc2 vf1, 0(out)
                        }
                    }
                    {
                        u8 *out = (u8 *)(uintptr_t)(packet + 0x10u);
                        const LineVector *modulation;
                        if (index < 2)
                            modulation = &node->modulation_a;
                        else
                            modulation = &node->modulation_b;
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(modulation)
                            sqc2 vf1, 0(out)
                        }
                    }
                    {
                        u8 *out = (u8 *)(uintptr_t)(packet + 0x20u);
                        const LineVector *uv = &frame.uv[(u32)index];
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(uv)
                            sqc2 vf1, 0(out)
                        }
                    }
                    {
                        u8 *out = (u8 *)(uintptr_t)(packet + 0x30u);
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(header)
                            sqc2 vf1, 0(out)
                        }
                    }
                    ++index;
                    D_00470228 = packet + 0x40u;
vertex_test:
                    ;
                } while (index < 4);
            }

            D_00470290 += 0xC;
            D_00470294 += 0xC;
            D_00470298 += 4;
            emit_render_packet_state(-1);
            node = node->next;
texture_test:
            ;
        } while (node != sentinel);
        flush_render_packet_batch();
    }
    queue_zbuf_register_update(0, 0);
}
