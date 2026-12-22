#include "m2c_prelude.h"

typedef struct {
    f32 x, y, z, w;
} MotionVec4 __attribute__((aligned(16)));

typedef struct {
    f32 min_x, min_y, max_x, max_y;
} MotionBounds2;

typedef struct {
    u8 before_center[0x20];
    MotionVec4 center;
    f32 radius;
} MotionBoundCenter;

typedef struct {
    u32 unused;
    u32 first_bound;
    u32 second_bound;
    MotionBoundCenter *center;
} MotionBoundSource;

typedef struct MotionBoundsNode {
    MotionVec4 rotation;
    MotionVec4 position;
    u8 other[0x10];
    u32 flags;
    MotionBoundSource *bounds;
    struct MotionBoundsNode *child;
    struct MotionBoundsNode *next;
} MotionBoundsNode;

typedef struct {
    u8 transform[0x60];
    MotionVec4 scale;
} MotionOverride;

extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void discard_vu_matrix_states(u32);
extern void copy_vu_matrix_stack_top_or_load(const void *);
extern void transform_vectors_with_vu_matrix(void *);
extern void apply_quaternion_transform_to_vu_matrix(const void *, const void *);
extern void invert_affine_matrix_or_current_vu_transform(const void *);
extern f32 normalize_vector3_in_place(f32 *);
extern const MotionVec4 D_00459390[4];
extern f32 D_0046FD40;
extern f32 D_0046FD44;

void FUN_00140010(MotionBoundsNode *node, MotionOverride ***stream, MotionBounds2 *bounds)
{
    struct {
        MotionVec4 center;
        MotionVec4 basis[4];
        MotionVec4 position;
        MotionVec4 direction;
    } frame;
    MotionOverride *override;

    push_vu_register_state(0);
    do {
        override = **stream;
        ++*stream;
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

        if (node->bounds != 0 && !(node->flags & 0x20000000u)) {
            MotionBoundSource *record;
            MotionBoundCenter *center;
            f32 radius;
            f32 edge;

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

            record = node->bounds;
            if (record->first_bound != 0 || record->second_bound != 0) {
                center = record->center;
                if (center != 0) {
                    MotionVec4 *out = &frame.center;
                    const MotionVec4 *in = &center->center;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(in)
                        vmulax.xyzw acc, vf28, vf1x
                        vmadday.xyzw acc, vf29, vf1y
                        vmaddaz.xyzw acc, vf30, vf1z
                        vmaddw.xyzw vf1, vf31, vf0w
                        sqc2 vf1, 0(out)
                    }
                    radius = center->radius;
                } else {
                    MotionVec4 *out = &frame.center;
                    /* VU0 macro code */
                    asm volatile {
                        sqc2 vf31, 0(out)
                    }
                    if (node->child != 0) {
                        radius = D_0046FD40;
                    } else {
                        radius = D_0046FD44;
                    }
                }
                edge = frame.center.x - radius;
                if (!(bounds->min_x <= edge)) {
                    bounds->min_x = edge;
                }
                edge = frame.center.x + radius;
                if (bounds->max_x < edge) {
                    bounds->max_x = edge;
                }
                edge = frame.center.y - radius;
                if (!(bounds->min_y <= edge)) {
                    bounds->min_y = edge;
                }
                edge = frame.center.y + radius;
                if (bounds->max_y < edge) {
                    bounds->max_y = edge;
                }
            }
            pop_vu_register_states(1);
        }
        if (node->child != 0) {
            FUN_00140010(node->child, stream, bounds);
        }
        copy_vu_matrix_stack_top_or_load(0);
        node = node->next;
    } while (node != 0);
    discard_vu_matrix_states(1);
}
