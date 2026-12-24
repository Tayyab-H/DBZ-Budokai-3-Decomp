#include "m2c_prelude.h"
#include "motion_object.h"
#include <stddef.h>

typedef union RigVector {
    u128 alignment;
    f32 lane[4];
    MotionQuaternion quaternion;
} RigVector;

typedef struct RigBasis {
    RigVector previous, current, previous_delta, delta, velocity;
} RigBasis;

typedef struct RigMatrix {
    RigVector row[4];
} RigMatrix;

typedef struct RigNode RigNode;
struct RigNode {
    RigMatrix world;
    RigBasis first;
    u8 unused_90[0x30];
    RigVector cached_input;
    RigBasis second;
    RigNode *previous, *next;
    const void *resource;
    s8 reload_required;
};

typedef struct RigSettings {
    u8 unused_00[0x18];
    u32 flags;
    u8 unused_1c[4];
    RigVector angle_scale;
    u8 unused_30[0x38];
    f32 velocity_decay, wave_scale;
} RigSettings;

typedef struct RigResource {
    RigVector reference, local_translation;
    u8 unused_20[0x28];
    s16 sample_index;
} RigResource;

typedef struct RigSample {
    RigMatrix matrix;
    RigVector reference;
} RigSample;

typedef struct RigMotion {
    u32 unused_00[2];
    const RigSample *sample[];
} RigMotion;

typedef struct RigStack {
    RigVector first_delta, second_delta, wave, bias, angles, rotation;
    RigVector impulse, goal, difference, transformed_origin;
} RigStack;

typedef char RigLayout[(offsetof(RigNode, previous)==0x120 &&
    offsetof(RigNode,reload_required)==0x12c && offsetof(RigSettings,wave_scale)==0x6c &&
    offsetof(RigResource,sample_index)==0x48 && sizeof(RigStack)==0xa0) ? 1 : -1];

extern s32 D_00470590, D_004705BC;
extern RigSettings *D_00470598;
extern RigNode *D_0047059C;
extern RigResource *D_004705A0;
extern RigMotion *D_004705B0;
extern RigBasis *D_004705B4, *D_004705B8;
extern RigMatrix *D_0046FDA0, *D_0046FDB0;
extern void save_vu_matrix_and_load_optional(const void *);
extern void transform_vectors_with_vu_matrix(const void *);
extern void invert_affine_matrix_or_current_vu_transform(const void *);
extern void scale_vector4(f32, f32 *, const f32 *);
extern f32 normalize_vector3_in_place(f32 *);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void FUN_001d2f10(RigVector *);
extern void FUN_001d3070(const void *, const void *);
extern void FUN_001d2cb0(void);
extern f32 sinf_0011f4c0(f32);
extern const f32 *get_shared_render_aux_vector(void);
extern f32 get_render_scalar_value(void);

static inline f32 absolute_difference(f32 difference)
{
    if (difference < 0.0f)
        difference = -difference;
    return difference;
}

static inline void rig_sub(const RigVector *left, const RigVector *right, RigVector *destination)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(left)
        lqc2 vf2, 0(right)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(destination)
    }
}

static inline void rig_add(const RigVector *left, const RigVector *right, RigVector *destination)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(left)
        lqc2 vf2, 0(right)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(destination)
    }
}

static inline void rig_add_inplace(RigVector *velocity,const RigVector *delta)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(velocity)
        lqc2 vf2, 0(delta)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(velocity)
    }
}

void FUN_001d33e0(void)
{
    RigStack stack;
    s32 use_previous = D_00470590;
    RigSettings *settings = D_00470598;
    RigNode *node = D_0047059C;
    RigResource *resource = D_004705A0;
    RigMotion *motion = D_004705B0;
    RigMatrix *matrices = D_0046FDA0;
    RigMatrix *basis = D_0046FDB0;
    RigBasis *first = D_004705B4;
    RigBasis *second = D_004705B8;
    s32 reloaded = 0;
    RigSettings *wave_settings;
    f32 wave_amplitude, render_scale;
    const f32 *auxiliary;

    if (!use_previous) {
        f32 difference_x, difference_y, difference_z, difference_w;
        const RigSample *sample = motion->sample[resource->sample_index];
        node->reload_required = 0;
        difference_x = sample->reference.lane[0] - resource->reference.lane[0];
        difference_x = difference_x < 0.0f ? -difference_x : difference_x;
        if (!(difference_x <= 0.001f)) goto reload;
        difference_y = sample->reference.lane[1] - resource->reference.lane[1];
        difference_y = difference_y < 0.0f ? -difference_y : difference_y;
        if (!(difference_y <= 0.001f)) goto reload;
        difference_z = sample->reference.lane[2] - resource->reference.lane[2];
        difference_z = difference_z < 0.0f ? -difference_z : difference_z;
        if (!(difference_z <= 0.001f)) goto reload;
        difference_w = sample->reference.lane[3] - resource->reference.lane[3];
        difference_w = difference_w < 0.0f ? -difference_w : difference_w;
        if (difference_w <= 0.001f) goto basis_transform;
reload:
        {
            const RigVector *vector;
            RigVector *out=&node->cached_input;
            sample=motion->sample[resource->sample_index];
            vector=&sample->reference;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(vector)
                sqc2 vf1, 0(out)
                lqc2 vf1, 0(sample)
                lqc2 vf2, 0x10(sample)
                lqc2 vf3, 0x20(sample)
                lqc2 vf4, 0x30(sample)
                sqc2 vf1, 0(node)
                sqc2 vf2, 0x10(node)
                sqc2 vf3, 0x20(node)
                sqc2 vf4, 0x30(node)
            }
            reloaded = 1;
            node->reload_required = (s8)reloaded;
        }
    } else {
        reloaded = node->reload_required;
    }

basis_transform:
    save_vu_matrix_and_load_optional(basis);
    {
        const RigVector *translation = &resource->local_translation;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(translation)
            vmulax.xyzw ACC, vf28, vf1x
            vmadday.xyzw ACC, vf29, vf1y
            vmaddaz.xyzw ACC, vf30, vf1z
            vmaddw.xyzw vf31, vf31, vf0w
        }
    }
    transform_vectors_with_vu_matrix(node);
    /* VU0 macro code */
    asm volatile {
        sqc2 vf28, 0(matrices)
        sqc2 vf29, 0x10(matrices)
        sqc2 vf30, 0x20(matrices)
        sqc2 vf31, 0x30(matrices)
    }
    {
        RigVector *origin=&stack.transformed_origin;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf31, 0(origin)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
    if (node->previous == 0) {
        RigSettings *scale_settings;
        {
            RigVector *destination = &first->previous;
            const RigVector *source = &first->current;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(destination)
            }
        }
        {
            RigVector *destination = &first->current;
            const RigVector *source = &stack.transformed_origin;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(destination)
            }
        }
        {
            RigVector *destination = &first->previous_delta;
            const RigVector *source = &first->delta;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(destination)
            }
        }
        { RigVector *destination=&first->delta; const RigVector *left=&first->current; const RigVector *right=&first->previous; rig_sub(left,right,destination); }
        scale_settings = D_00470598;
        { RigVector *destination=&stack.first_delta; const RigVector *left=&first->delta; const RigVector *right=&first->previous_delta; rig_sub(left,right,destination); }
        { RigVector *velocity=&first->velocity; const RigVector *delta=&stack.first_delta; rig_add_inplace(velocity,delta); }
        scale_vector4(scale_settings->velocity_decay, first->velocity.lane, first->velocity.lane);
    }
    if (reloaded != 0)
        return;
    if (node->next == 0 && !(settings->flags & 0x10u))
        return;

    { RigVector *destination=&stack.difference; const RigVector *left=&second->current; const RigVector *right=&first->previous; rig_sub(left,right,destination); }
    {
        RigVector *impulse=&stack.impulse;
        const RigVector *delta=&first->delta;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(delta)
            vsub.xyz vf1, vf0, vf1
            sqc2 vf1, 0(impulse)
        }
    }
    if (!(settings->flags & 8u)) {
        RigSettings *bias_settings = D_00470598;
        stack.bias.lane[0] = 0.0f;
        stack.bias.lane[1] = -0.027222225f * bias_settings->wave_scale;
        stack.bias.lane[2] = 0.0f;
        stack.bias.lane[3] = 1.0f;
        { RigVector *impulse=&stack.impulse; const RigVector *bias=&stack.bias; rig_add_inplace(impulse,bias); }
    }
    FUN_001d2f10(&stack.impulse);
    wave_settings = D_00470598;
    D_004705BC = (s32)((u32)D_004705BC + 1u);
    wave_amplitude = 0.5f + 0.5f * sinf_0011f4c0(3.1415927f * ((f32)(D_004705BC % 60) / 60.0f));
    auxiliary = get_shared_render_aux_vector();
    {
        RigVector *wave = &stack.wave;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(auxiliary)
            sqc2 vf1, 0(wave)
        }
    }
    scale_vector4(wave_amplitude * (1.0f / wave_settings->wave_scale), stack.wave.lane, stack.wave.lane);
    { RigVector *impulse=&stack.impulse; const RigVector *wave=&stack.wave; rig_add(impulse,wave,impulse); }
    { RigVector *impulse=&stack.impulse; const RigVector *velocity=&second->velocity; rig_add(impulse,velocity,impulse); }
    render_scale = get_render_scalar_value();
    scale_vector4(render_scale, stack.impulse.lane, stack.impulse.lane);
    { RigVector *goal=&stack.goal; const RigVector *difference=&stack.difference; const RigVector *impulse=&stack.impulse; rig_add(difference,impulse,goal); }
    save_vu_matrix_and_load_optional(matrices);
    invert_affine_matrix_or_current_vu_transform(0);
    {
        RigVector *output = &stack.difference;
        const RigVector *input = &stack.difference;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(input)
            vmulax.xyzw ACC, vf28, vf1x
            vmadday.xyzw ACC, vf29, vf1y
            vmaddz.xyz vf1, vf30, vf1z
            sqc2 vf1, 0(output)
        }
    }
    {
        RigVector *output = &stack.goal;
        const RigVector *input = &stack.goal;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(input)
            vmulax.xyzw ACC, vf28, vf1x
            vmadday.xyzw ACC, vf29, vf1y
            vmaddz.xyz vf1, vf30, vf1z
            sqc2 vf1, 0(output)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
    normalize_vector3_in_place(stack.difference.lane);
    normalize_vector3_in_place(stack.goal.lane);
    build_half_angle_quaternion(stack.rotation.lane, stack.difference.lane, stack.goal.lane);
    motion_quaternion_to_euler_angles(&stack.angles.lane[0], &stack.angles.lane[1],
        &stack.angles.lane[2], &stack.rotation.quaternion);
    {
        const RigVector *source = &second->current;
        RigVector *destination = &second->previous;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
    /* Retail lifts the angle quad; the downstream 0013B2B0 reads XYZ only. */
    {
        RigVector *angles=&stack.angles;
        const RigVector *right=&settings->angle_scale;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(angles)
            lqc2 vf2, 0(right)
            vmul.xyzw vf1, vf1, vf2
            sqc2 vf1, 0(angles)
        }
    }
    FUN_001d3070(stack.angles.lane, 0);
    FUN_001d2cb0();
    {
        RigSettings *scale_settings;
        { RigVector *destination=&second->delta; const RigVector *left=&second->current; const RigVector *right=&second->previous; rig_sub(left,right,destination); }
        scale_settings = D_00470598;
        { RigVector *destination=&stack.second_delta; const RigVector *left=&second->delta; const RigVector *right=&second->previous_delta; rig_sub(left,right,destination); }
        { RigVector *velocity=&second->velocity; const RigVector *delta=&stack.second_delta; rig_add_inplace(velocity,delta); }
        scale_vector4(scale_settings->velocity_decay, second->velocity.lane, second->velocity.lane);
    }
}
