#include "m2c_prelude.h"
#include <stddef.h>

typedef struct MotionQuaternion { f32 x, y, z, w; } MotionQuaternion;
typedef struct MotionVector4 { f32 x, y, z, w; } MotionVector4;
typedef union { u128 aligned; f32 value[4]; MotionQuaternion quaternion; } RigVector;
typedef union { RigVector column[4]; f32 flat[16]; f32 row[4][4]; } RigMatrix;
typedef struct { RigMatrix orientation; RigVector rotation; } RigState;
typedef struct {
    u8 pad00[0x10];
    RigVector translation;
    u8 pad20[0x28];
    s16 matrix_index;
} RigResource;
typedef struct RigNode RigNode;
struct RigNode {
    RigMatrix world;
    u8 pad40[0x50];
    RigVector limits_origin;
    RigVector blend_from;
    u8 padB0[0x10];
    RigVector rotation;
    u8 padD0[0x54];
    const RigNode *next;
    const RigResource *resource;
};
typedef struct {
    u8 pad00[0x18];
    u32 flags;
    u8 pad1C[0x14];
    RigVector limits_upper;
    RigVector limits_lower;
    u8 pad50[0x14];
    f32 weight;
    u8 pad68[0x108];
    RigVector alternate_translation;
} RigSettings;
typedef struct {
    u8 pad00[8];
    RigState *state[256];
    RigMatrix *matrix;
} RigMotion;
typedef struct { RigMotion *motion; } RigDriver;
typedef struct { RigVector current, desired; } RigPositions;

typedef char RigOffsets[
    sizeof(RigMatrix) == 0x40 && offsetof(RigState, rotation) == 0x40 &&
    offsetof(RigResource, matrix_index) == 0x48 &&
    offsetof(RigNode, next) == 0x124 && offsetof(RigNode, resource) == 0x128 &&
    offsetof(RigNode, rotation) == 0xC0 && offsetof(RigMotion, matrix) == 0x408 &&
    offsetof(RigSettings, alternate_translation) == 0x170 ? 1 : -1];

extern RigDriver *D_00470594;
extern RigSettings *D_00470598;
extern RigNode *D_0047059C;
extern RigMatrix *D_0046FDA0;
extern RigPositions *D_004705B8;
extern const RigVector D_0044A1B0[];
extern const RigMatrix D_003F0800[];

extern void save_vu_matrix_and_load_optional(const void *);
extern void FUN_0013b2b0(const f32 *);
extern void motion_matrix_to_quaternion(MotionQuaternion *, const f32 *);
extern void multiply_quaternion_xyzw(f32 *, const f32 *, const f32 *);
extern void motion_quaternion_to_euler_angles(f32 *, f32 *, f32 *, const MotionQuaternion *);
extern void lerp_motion_quaternion_shortest_arc(f32, MotionQuaternion *, const MotionQuaternion *, const MotionQuaternion *);
extern void normalize_motion_quaternion(MotionQuaternion *, const MotionQuaternion *);
extern void write_motion_matrix_from_quaternion(f32 *, const MotionQuaternion *, const MotionVector4 *);
extern void select_character_transform_matrix_with_vu_save(void *, s32, f32 *);
extern void transform_vectors_with_vu_matrix(const f32 [4][4]);

void FUN_001d3070(const void *angles_in, const void *rotation_in)
{
    RigDriver *driver;
    RigSettings *settings;
    RigNode *node;
    const RigResource *resource;
    RigMotion *motion;
    RigState *state;
    RigVector rotation, angles, limit;
    const RigVector *origin;
    f32 weight;

    driver = D_00470594;
    settings = D_00470598;
    node = D_0047059C;
    angles = D_0044A1B0[0];
    resource = node->resource;
    motion = driver->motion;
    /* The #AMG relocator assigns this slot in the same order that the
     * owning motion object builds its state and source-matrix tables. */
    state = motion->state[resource->matrix_index];

    if (angles_in != NULL) {
        save_vu_matrix_and_load_optional(node);
        FUN_0013b2b0(angles_in);
        motion_matrix_to_quaternion(&rotation.quaternion, NULL);
        /* VU0 macro code */
        asm volatile {
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    } else {
        multiply_quaternion_xyzw(rotation.value, node->rotation.value, rotation_in);
    }

    motion_quaternion_to_euler_angles(&angles.value[0], &angles.value[1], &angles.value[2], &rotation.quaternion);
    origin = &node->limits_origin;
    if (!(settings->flags & 0x20)) {
        RigVector *limit_out = &limit;
        const RigVector *upper = &settings->limits_upper;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(origin)
            lqc2 vf2, 0(upper)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(limit_out)
        }
        {
            RigVector *out = &angles;
            const RigVector *in = &angles;
            const RigVector *bound = &limit;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(in)
                lqc2 vf2, 0(bound)
                vmini.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        }
        {
            RigVector *bound = &limit;
            const RigVector *lower = &settings->limits_lower;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(origin)
                lqc2 vf2, 0(lower)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(bound)
            }
        }
        {
            RigVector *out = &angles;
            const RigVector *in = &angles;
            const RigVector *bound = &limit;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(in)
                lqc2 vf2, 0(bound)
                vmax.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        }
    }
    if (settings->flags & 1) angles.value[0] = origin->value[0];
    if (settings->flags & 2) angles.value[1] = origin->value[1];
    if (settings->flags & 4) angles.value[2] = origin->value[2];

    save_vu_matrix_and_load_optional(D_003F0800);
    weight = settings->weight;
    FUN_0013b2b0(angles.value);
    motion_matrix_to_quaternion(&rotation.quaternion, NULL);
    if (!(weight <= 1.0f)) {
        weight = 1.0f;
    } else {
        weight = weight < 0.0f ? 0.0f : weight;
    }
    if (!(weight <= 0.0f)) {
        lerp_motion_quaternion_shortest_arc(weight, &rotation.quaternion, &rotation.quaternion, &node->blend_from.quaternion);
        normalize_motion_quaternion(&rotation.quaternion, &rotation.quaternion);
        write_motion_matrix_from_quaternion(NULL, &rotation.quaternion, NULL);
    }

    {
        RigVector *out = &node->rotation;
        const RigVector *value = &rotation;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(value)
            sqc2 vf1, 0(out)
        }
    }
    {
        RigVector *out = &state->rotation;
        const RigVector *value = &rotation;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(value)
            sqc2 vf1, 0(out)
        }
    }
    {
        RigMatrix *out = &state->orientation;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf28, 0(out)
            sqc2 vf29, 0x10(out)
            sqc2 vf30, 0x20(out)
            sqc2 vf31, 0x30(out)
        }
    }
    {
        RigNode *out = node;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf28, 0(out)
            sqc2 vf29, 0x10(out)
            sqc2 vf30, 0x20(out)
            sqc2 vf31, 0x30(out)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }

    select_character_transform_matrix_with_vu_save(motion, resource->matrix_index,
        motion->matrix[resource->matrix_index].flat);
    save_vu_matrix_and_load_optional(NULL);
    transform_vectors_with_vu_matrix(motion->matrix[resource->matrix_index].row);
    {
        RigMatrix *out = D_0046FDA0;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf28, 0(out)
            sqc2 vf29, 0x10(out)
            sqc2 vf30, 0x20(out)
            sqc2 vf31, 0x30(out)
        }
    }
    if (settings->flags & 0x10) {
        const RigVector *input = &settings->alternate_translation;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(input)
            vmulax.xyzw ACC, vf28, vf1
            vmadday.xyzw ACC, vf29, vf1
            vmaddaz.xyzw ACC, vf30, vf1
            vmaddw.xyzw vf31, vf31, vf0
        }
    } else {
        /* The shared rig dispatcher requires a successor in this mode. */
        const RigVector *input = &node->next->resource->translation;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(input)
            vmulax.xyzw ACC, vf28, vf1
            vmadday.xyzw ACC, vf29, vf1
            vmaddaz.xyzw ACC, vf30, vf1
            vmaddw.xyzw vf31, vf31, vf0
        }
    }
    {
        RigVector *out = &D_004705B8->desired;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf31, 0(out)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
}
