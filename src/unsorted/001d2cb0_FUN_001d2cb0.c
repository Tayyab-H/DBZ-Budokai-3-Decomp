#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 aligned; f32 value[4]; } RigConstraintVector;
typedef struct {
    RigConstraintVector position;
    s32 padding[4];
} RigPointSetting;
typedef struct {
    u8 pad00[0x1E];
    s16 count;
    u8 pad20[0x60];
    RigPointSetting point[];
} RigConstraints;
typedef struct { u8 pad00[0x10]; RigConstraintVector mapped_points[8]; } RigConstraintDriver;
typedef struct { u8 pad00[0x50]; RigConstraintVector previous_position; } RigConstraintNode;
typedef struct { RigConstraintVector current_position, desired_position; } RigBasisPositions;

extern RigConstraintDriver *D_00470594;
extern RigConstraints *D_00470598;
extern RigConstraintNode *D_0047059C;
extern RigBasisPositions *D_004705B8;
extern const void *D_0046FDA0;
extern const u128 D_0044A1C0[];

extern f32 normalize_vector3_in_place(f32 *);
extern f32 dot_product_xyz(const f32 *, const f32 *);
extern void scale_vector4(f32, f32 *, const f32 *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, const f32 *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void invert_affine_matrix_or_current_vu_transform(const void *);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void FUN_001d3070(const void *, const void *);

void FUN_001d2cb0(void)
{
    RigConstraintDriver *driver = D_00470594;
    RigConstraints *settings = D_00470598;
    RigConstraintNode *node = D_0047059C;
    RigBasisPositions *basis = D_004705B8;
    const void *original_matrix = D_0046FDA0;
    RigConstraintVector sample, unit_direction, desired_delta, world_delta, limited, quaternion;
    s32 index;
    {
        const volatile u128 *template_vector = D_0044A1C0;
        volatile u128 *snapshot = &sample.aligned;
        *snapshot = *template_vector;
    }

    if (settings->count == 0) return;
    for (index = 0; index < settings->count; ++index) {
        const RigPointSetting *point = (const RigPointSetting *)((const u8 *)settings + (u32)index * 0x20 + 0x80);
        f32 radius, length;
        {
            RigConstraintVector *output = &sample;
            const RigConstraintVector *input = (const RigConstraintVector *)((const u8 *)driver + (u32)index * 0x10 + 0x10);
            /* VU0: snapshot the aligned mapped position. */
            asm volatile {
                lqc2 vf1, 0(input)
                sqc2 vf1, 0(output)
            }
        }
        {
            RigConstraintVector *output = &unit_direction;
            const RigConstraintVector *other = &basis->desired_position;
            const RigConstraintVector *input = &sample;
            /* VU0: native XYZ direction, retaining the W lane. */
            asm volatile {
                lqc2 vf1, 0(other)
                lqc2 vf2, 0(input)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(output)
            }
        }
        radius = point->position.value[3];
        length = normalize_vector3_in_place(unit_direction.value);
        if (!(radius <= length)) {
            {
                RigConstraintVector *delta = &desired_delta;
                const RigConstraintVector *desired = &basis->desired_position;
                const RigConstraintVector *previous = &node->previous_position;
                /* VU0: original difference from the node's previous position. */
                asm volatile {
                    lqc2 vf1, 0(desired)
                    lqc2 vf2, 0(previous)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(delta)
                }
            }
            {
                RigConstraintVector *delta = &world_delta;
                const RigConstraintVector *nearest = &sample;
                /* VU0: native correction direction relative to the sampled position. */
                asm volatile {
                    lqc2 vf1, 0(basis)
                    lqc2 vf2, 0(nearest)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(delta)
                }
            }
            if (!(dot_product_xyz(unit_direction.value, world_delta.value) <= 0.0f)) {
                RigConstraintVector *output;
                const RigConstraintVector *left, *right;
                scale_vector4(radius - length, unit_direction.value, unit_direction.value);
                left = &desired_delta;
                right = &unit_direction;
                output = &limited;
                /* VU0: add the positive projection correction. */
                asm {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(output)
                }
            } else {
                RigConstraintVector *output;
                const RigConstraintVector *left, *right;
                scale_normalize_xyz_copy_and_return_length(radius, world_delta.value, world_delta.value);
                left = &sample;
                right = &world_delta;
                output = &limited;
                /* VU0: clamp the correction from the sample. */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(output)
                }
                {
                    RigConstraintVector *inout = &limited;
                    const RigConstraintVector *previous = &node->previous_position;
                    /* VU0: use the same local origin for both directions. */
                    asm volatile {
                        lqc2 vf1, 0(inout)
                        lqc2 vf2, 0(previous)
                        vsub.xyz vf1, vf1, vf2
                        sqc2 vf1, 0(inout)
                    }
                }
            }
            save_vu_matrix_and_load_optional(original_matrix);
            invert_affine_matrix_or_current_vu_transform(NULL);
            {
                RigConstraintVector *out = &desired_delta;
                const RigConstraintVector *in = &desired_delta;
                /* VU0: transform the desired direction in the inverse basis. */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw ACC, vf28, vf1
                    vmadday.xyzw ACC, vf29, vf1
                    vmaddz.xyz vf1, vf30, vf1
                    sqc2 vf1, 0(out)
                }
            }
            {
                RigConstraintVector *out = &limited;
                const RigConstraintVector *in = &limited;
                /* VU0: transform the limited direction, then restore the basis. */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw ACC, vf28, vf1
                    vmadday.xyzw ACC, vf29, vf1
                    vmaddz.xyz vf1, vf30, vf1
                    sqc2 vf1, 0(out)
                    vmove.xyzw vf28, vf24
                    vmove.xyzw vf29, vf25
                    vmove.xyzw vf30, vf26
                    vmove.xyzw vf31, vf27
                }
            }
            normalize_vector3_in_place(desired_delta.value);
            normalize_vector3_in_place(limited.value);
            build_half_angle_quaternion(quaternion.value, desired_delta.value, limited.value);
            FUN_001d3070(NULL, &quaternion);
        }
    }
}
