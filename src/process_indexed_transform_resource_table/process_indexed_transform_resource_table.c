#include "m2c_prelude.h"

typedef struct {
    f32 x, y, z, w;
} MotionVec4 __attribute__((aligned(16)));

typedef struct TransformResourceList TransformResourceList;
typedef struct TransformBounds TransformBounds;

typedef struct {
    u8 before_center[0x20];
    MotionVec4 center;
    f32 radius;
} MotionCullCenter;

typedef struct {
    u32 unknown;
    TransformResourceList *resources;
    u32 other;
    MotionCullCenter *cull;
} MotionResourceContext;

typedef struct MotionResourceNode {
    MotionVec4 rotation;
    MotionVec4 position;
    u8 other[0x10];
    u32 flags;
    MotionResourceContext *resources;
    u8 hierarchy_unused[8];
} MotionResourceNode;

typedef struct {
    u8 earlier[8];
    MotionResourceNode *pose;
    u32 other;
} MotionPoseEntry;

typedef struct MotionMatrixGraph {
    u32 other;
    MotionPoseEntry *entries;
    struct MotionMatrixGraph *child;
    struct MotionMatrixGraph *next;
} MotionMatrixGraph;

typedef struct {
    s32 index;
    u32 other;
} MotionPoseSelector;

typedef struct {
    u8 transform[0x60];
    MotionVec4 scale;
} MotionOverride;

typedef s32 (*MotionNodePredicate)(MotionResourceNode *);
extern MotionNodePredicate D_0047CAC4[];

extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void discard_vu_matrix_states(u32);
extern void copy_vu_matrix_stack_top_or_load(const void *);
extern void transform_vectors_with_vu_matrix(const void *);
extern void apply_quaternion_transform_to_vu_matrix(const void *, const void *);
extern void invert_affine_matrix_or_current_vu_transform(const void *);
extern f32 normalize_vector3_in_place(f32 *);
extern s32 is_transform_position_rejected_by_bounds(const TransformBounds *, const f32 *, f32);
extern u32 process_transform_resource_list(TransformResourceList *, u32 **);
extern const MotionVec4 D_00459390[4];

void process_indexed_transform_resource_table(MotionMatrixGraph *graph, MotionPoseSelector **stream,
                                              MotionOverride ***overrides, u32 *first_dma, u32 **dma)
{
    struct {
        MotionVec4 basis[4];
        MotionVec4 position;
        MotionVec4 direction;
        MotionVec4 center;
    } frame;
    MotionNodePredicate predicate = D_0047CAC4[0];
    register MotionResourceNode *node;
    push_vu_register_state(0);
    do {
        s32 selected;
        MotionOverride *override;
        override = **overrides;
        ++*overrides;
        selected = (*stream)->index;
        if (selected < 0 || (node = graph->entries[selected].pose) == 0) {
            node = graph->entries[0].pose;
            selected = -1;
        }

        if (override != 0) {
            const MotionVec4 *position = &node->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddaz.xyzw acc, vf30, vf1z
                vmaddw.xyzw vf31, vf31, vf0w
            }
            transform_vectors_with_vu_matrix(override);
            {
                const MotionVec4 *scale = &override->scale;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(scale)
                    vmulx.xyz vf28, vf28, vf1x
                    vmuly.xyz vf29, vf29, vf1y
                    vmulz.xyz vf30, vf30, vf1z
                }
            }
        } else {
            apply_quaternion_transform_to_vu_matrix(&node->rotation, &node->position);
        }

        if (selected != -1 && node->resources != 0 && node->resources->resources != 0) {
            MotionCullCenter *auxiliary = node->resources->cull;
            u32 *tag;
            u32 resource;
            push_vu_register_state(0);
            if (node->flags & 0xC000u) {
                {
                    MotionVec4 *saved = &frame.position;
                    /* VU0 macro code */
                    asm volatile {
                        sqc2 vf31, 0(saved)
                    }
                }
                {
                    const MotionVec4 *basis = D_00459390;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf28, 0(basis)
                        lqc2 vf29, 0x10(basis)
                        lqc2 vf30, 0x20(basis)
                        lqc2 vf31, 0x30(basis)
                    }
                }
                if (node->flags & 0x8000u) {
                    {
                        MotionVec4 *out = &frame.direction;
                        const MotionVec4 *in = &frame.position;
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
                        MotionVec4 *dir = &frame.direction;
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(dir)
                            vsub.xyz vf1, vf0, vf1
                            sqc2 vf1, 0(dir)
                        }
                    }
                } else {
                    frame.direction.x = 0.0f;
                    frame.direction.y = 0.0f;
                    frame.direction.z = -1.0f;
                    frame.direction.w = 1.0f;
                }
                invert_affine_matrix_or_current_vu_transform(0);
                {
                    MotionVec4 *out = &frame.direction;
                    const MotionVec4 *in = &frame.direction;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(in)
                        vmulax.xyzw acc, vf28, vf1x
                        vmadday.xyzw acc, vf29, vf1y
                        vmaddz.xyz vf1, vf30, vf1z
                        sqc2 vf1, 0(out)
                    }
                }
                frame.direction.y = 0.0f;
                if (normalize_vector3_in_place(&frame.direction.x) != 0.0f) {
                    frame.basis[0].x = frame.direction.z;
                    frame.basis[0].y = 0.0f;
                    frame.basis[0].z = -frame.direction.x;
                    frame.basis[0].w = 0.0f;
                    frame.basis[1].x = 0.0f;
                    frame.basis[1].y = 1.0f;
                    frame.basis[1].z = 0.0f;
                    frame.basis[1].w = 0.0f;
                    frame.basis[2].x = frame.direction.x;
                    frame.basis[2].y = 0.0f;
                    frame.basis[2].z = frame.direction.z;
                    frame.basis[2].w = 0.0f;
                    {
                        MotionVec4 *basis = &frame.basis[0];
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf28, 0(basis)
                            lqc2 vf29, 0x10(basis)
                            lqc2 vf30, 0x20(basis)
                            lqc2 vf31, 0x30(basis)
                        }
                    }
                    {
                        MotionVec4 *saved = &frame.position;
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf31, 0(saved)
                        }
                    }
                    if (override != 0) {
                        const MotionVec4 *scale = &override->scale;
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(scale)
                            vmulx.xyz vf28, vf28, vf1x
                            vmuly.xyz vf29, vf29, vf1y
                            vmulz.xyz vf30, vf30, vf1z
                        }
                    }
                } else {
                    copy_vu_matrix_stack_top_or_load(0);
                }
            }

            if (auxiliary != 0 && auxiliary->radius != 0.0f) {
                {
                    MotionVec4 *out = &frame.center;
                    const MotionVec4 *in = &auxiliary->center;
                    /* VU0 macro code */
                    asm volatile {
                lqc2 vf1, 0(in)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddaz.xyzw acc, vf30, vf1z
                vmaddw.xyzw vf1, vf31, vf0w
                sqc2 vf1, 0(out)
                vmove.xyzw vf1, vf28
                vmove.xyzw vf2, vf29
                vmove.xyzw vf3, vf30
                vmove.xyzw vf4, vf31
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
                vmove.xyzw vf24, vf1
                vmove.xyzw vf25, vf2
                vmove.xyzw vf26, vf3
                vmove.xyzw vf27, vf4
                    }
                }
                {
                    MotionVec4 *out = &frame.center;
                    const MotionVec4 *in = &frame.center;
                    /* VU0 macro code */
                    asm volatile {
                lqc2 vf1, 0(in)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddaz.xyzw acc, vf30, vf1z
                vmaddw.xyzw vf1, vf31, vf0w
                sqc2 vf1, 0(out)
                vmove.xyzw vf1, vf28
                vmove.xyzw vf2, vf29
                vmove.xyzw vf3, vf30
                vmove.xyzw vf4, vf31
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
                vmove.xyzw vf24, vf1
                vmove.xyzw vf25, vf2
                vmove.xyzw vf26, vf3
                vmove.xyzw vf27, vf4
                    }
                }
                if (is_transform_position_rejected_by_bounds(0, &frame.center.x, auxiliary->radius)) {
                    pop_vu_register_states(1);
                    goto node_done;
                }
            }
            if (predicate != 0 && predicate(node) != 0) {
                pop_vu_register_states(1);
                goto node_done;
            }
            tag = *dma;
            resource = process_transform_resource_list(node->resources->resources, dma);
            if (resource != 0) {
                if (*first_dma != 0) {
                    tag[0] = 0x20000000u;
                    tag[1] = resource & 0x0FFFFFFFu;
                } else {
                    *first_dma = resource;
                }
            }
            pop_vu_register_states(1);
        }

node_done:
        ++*stream;
        if (graph->child != 0) {
            process_indexed_transform_resource_table(graph->child, stream, overrides, first_dma, dma);
        }
        copy_vu_matrix_stack_top_or_load(0);
        graph = graph->next;
    } while (graph != 0);
    discard_vu_matrix_states(1);
}
