#include "m2c_prelude.h"
#include <math.h>
#include <stddef.h>

typedef union { u128 align; f32 lanes[4]; } FacingVector;
typedef struct { FacingVector column[4]; } FacingMatrix;
typedef struct { FacingMatrix basis; FacingVector rotation, translation; } FacingJoint;
typedef struct { u8 before10[0x10]; FacingVector translation; u8 tail[0x30]; } FacingResourceJoint;
typedef struct { u8 before14[0x14]; FacingResourceJoint *local; } FacingResource;
typedef struct {
    s32 *event_status;
    FacingResource *resource;
    FacingJoint *joint[256];
    FacingMatrix *motion;
} FacingRig;
typedef struct {
    s16 unused00, upper_yaw, upper_joint, lower_joint;
    u8 before24[0x1C];
    s16 basis, transition;
} FacingMap;
typedef struct FacingActor FacingActor;
struct FacingActor {
    u8 before40[0x40];
    FacingVector close_origin;
    u8 before60[0x10];
    FacingVector far_origin;
    u8 before684[0x614];
    f32 current_y;
    u8 beforeB88[0x500];
    FacingRig *rig;
    FacingMap *map;
    u8 beforeC9C[0x10C];
    f32 time_scale;
    u8 beforeCAC[0xC];
    s16 action;
    u8 beforeCB8[0xA];
    f32 trigger_distance;
    u8 before1354[0x698];
    FacingActor *opponent;
    u8 before13A4[0x4C];
    s16 owner_index;
    u8 before18B0[0x50A];
    FacingVector focus;
    f32 blend, upper_yaw, torso_pitch, torso_yaw, hips_pitch, hips_yaw;
    s32 reset;
    u8 before1FFF[0x723];
    s8 tracking;
};
typedef struct {
    u8 before264[0x264];
    const FacingVector *forced_origin;
    u8 before88F0[0x8688];
    f32 tick;
    u8 before88F8[4];
    s32 mode;
    u8 before8944[0x48];
    s16 hold;
} FacingScene;
typedef char FacingLayout[(sizeof(FacingMatrix) == 0x40 && sizeof(FacingResourceJoint) == 0x50 &&
                           offsetof(FacingRig, motion) == 0x408 && offsetof(FacingMap, transition) == 0x26 &&
                           offsetof(FacingActor, focus) == 0x18B0 && offsetof(FacingActor, tracking) == 0x1FFF &&
                           offsetof(FacingScene, tick) == 0x88F0 && offsetof(FacingScene, hold) == 0x8944) ? 1 : -1];

extern FacingScene *D_00470570;
extern f32 MEM_CopySq_0011f680(f32, f32);
extern void motion_quaternion_to_euler_angles(f32 *, f32 *, f32 *, const FacingVector *);
extern void motion_float_angles_to_quaternion(FacingVector *, f32, f32, f32);
extern void lerp_motion_quaternion_shortest_arc(f32, FacingVector *, const FacingVector *, const FacingVector *);
extern void write_motion_matrix_from_quaternion(FacingMatrix *, const FacingVector *, const FacingVector *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void transform_vectors_with_vu_matrix(const FacingMatrix *);
extern void invert_affine_matrix_or_current_vu_transform(const void *);
extern void apply_quaternion_transform_to_vu_matrix(const FacingVector *, const FacingVector *);

static inline f32 facing_clamp(f32 value, f32 high, f32 low) {
    if (!(value <= high)) return high;
    if (value < low) return low;
    return value;
}

static inline f32 facing_abs(f32 value) {
    if (value < 0.0f) return -value;
    return value;
}

static inline f32 upper_half_weight(f32 blend) {
    if (blend < 0.5f) return blend;
    return 0.5f;
}

static inline f32 lower_half_weight(f32 blend) {
    if (!(blend <= 0.0f)) return blend;
    return 0.0f;
}

static inline f32 clamp_actor_blend(const FacingActor *actor) {
    if (!(actor->blend <= 1.0f)) return 1.0f;
    if (actor->blend < 0.0f) return 0.0f;
    return actor->blend;
}

static inline float sqrt_v(float x) { float r; /* EE FPU sqrt primitive */ asm volatile { sqrt.s r, x } return r; }

void FUN_001dcc90(FacingActor *actor)
{
    struct { FacingVector local; FacingMatrix saved_basis; FacingVector rotation, aim; struct { f32 pitch, yaw, roll; } angle; } scratch;
    FacingScene *scene = D_00470570;
    FacingRig *rig = actor->rig;
    FacingJoint *joint;
    s32 reset = 0;
    f32 interval = scene->tick * actor->time_scale;
    f32 mix, target, delta, amount, radius, pitch;

    if (actor->reset) {
        f32 initial;
        if (actor->tracking)
            initial = 1.0f;
        else
            initial = 0.0f;
        reset = 1;
        actor->blend = initial;
        actor->reset = 0;
    } else {
        if (scene->mode == 4 && scene->hold != 0)
            goto fade_out;
        if (actor->tracking) {
            f32 current = actor->blend;
            f32 advance = 0.1f * interval;
            actor->blend = current + advance;
        } else {
fade_out:
            {
                f32 current = actor->blend;
                f32 retreat = 0.1f * interval;
                actor->blend = current - retreat;
            }
        }
        actor->blend = clamp_actor_blend(actor);
    }

    if (actor->blend == 0.0f) {
        joint = rig->joint[actor->map->upper_yaw];
        motion_quaternion_to_euler_angles(&scratch.angle.pitch, &scratch.angle.yaw, &scratch.angle.roll, &joint->rotation);
        actor->upper_yaw = scratch.angle.yaw;
        joint = rig->joint[actor->map->upper_joint];
        motion_quaternion_to_euler_angles(&scratch.angle.pitch, &scratch.angle.yaw, &scratch.angle.roll, &joint->rotation);
        actor->torso_pitch = scratch.angle.pitch;
        actor->torso_yaw = scratch.angle.yaw;
        joint = rig->joint[actor->map->lower_joint];
        motion_quaternion_to_euler_angles(&scratch.angle.pitch, &scratch.angle.yaw, &scratch.angle.roll, &joint->rotation);
        actor->hips_pitch = scratch.angle.pitch;
        actor->hips_yaw = scratch.angle.yaw;
        return;
    }

    if (!reset && interval <= 0.0f)
        goto keep_aim;
    {
        s16 action = actor->opponent->action;
        if (action == 14) goto use_close;
        if (action == 11) goto use_close;
        if (action == 9) goto use_close;
        if (action == 4) goto use_close;
        if (action == 6) goto use_close;
        if (action == 5) goto use_close;
        if (action == 2) goto use_close;
        switch (action) {
        default: goto use_far;
        case 0: goto use_close;
        }
use_close:
            {
                FacingVector *destination = &scratch.aim;
                const FacingVector *source = &actor->opponent->close_origin;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    sqc2 vf1, 0(destination)
                }
            }
        goto copied_origin;
use_far:
            {
                FacingVector *destination = &scratch.aim;
                const FacingVector *source = &actor->opponent->far_origin;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    sqc2 vf1, 0(destination)
                }
            }
copied_origin:
        scratch.aim.lanes[1] = actor->opponent->current_y;
        if (scene->mode == 4 && actor->owner_index > -1 && actor->action == 0 &&
                !(actor->trigger_distance <= 36000.0f)) {
            {
                const FacingVector *source = scene->forced_origin;
                FacingVector *destination = &scratch.aim;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    sqc2 vf1, 0(destination)
                }
            }
            actor->blend = 1.0f;
            rig->event_status[(s32)actor->map->transition * 2 + 2] = 6;
        }
        {
            FacingVector *destination = &actor->focus;
            const FacingVector *source = &scratch.aim;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(destination)
            }
        }
    }
    goto have_aim;
keep_aim:
        {
            FacingVector *destination = &scratch.aim;
            const FacingVector *source = &actor->focus;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(destination)
            }
        }
have_aim:

    joint = rig->joint[actor->map->upper_joint];
    motion_quaternion_to_euler_angles(&scratch.angle.pitch, &scratch.angle.yaw, &scratch.angle.roll, &joint->rotation);
    save_vu_matrix_and_load_optional(actor);
    transform_vectors_with_vu_matrix(&rig->motion[actor->map->basis]);
    {
        const FacingVector *offset = &rig->resource->local[actor->map->upper_joint].translation;
        FacingMatrix *out;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(offset)
            vmulax.xyzw acc, vf28, vf1x
            vmadday.xyzw acc, vf29, vf1y
            vmaddaz.xyzw acc, vf30, vf1z
            vmaddw.xyzw vf31, vf31, vf0w
        }
        out = &scratch.saved_basis;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf28, 0(out)
            sqc2 vf29, 0x10(out)
            sqc2 vf30, 0x20(out)
            sqc2 vf31, 0x30(out)
        }
    }
    invert_affine_matrix_or_current_vu_transform(0);
    {
        FacingVector *destination;
        const FacingVector *source = &scratch.aim;
        destination = &scratch.local;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            vmulax.xyzw acc, vf28, vf1x
            vmadday.xyzw acc, vf29, vf1y
            vmaddaz.xyzw acc, vf30, vf1z
            vmaddw.xyzw vf1, vf31, vf0w
            sqc2 vf1, 0(destination)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
    mix = 2.0f * upper_half_weight(actor->blend);
    target = MEM_CopySq_0011f680(scratch.local.lanes[0], scratch.local.lanes[2]);
    delta = actor->torso_yaw - target;
    delta = facing_abs(delta);
    if (delta < 4.0142574f) {
        target = facing_clamp(target, 0.5235988f, -0.5235988f);
        if (reset)
            amount = 1.0f;
        else
            amount = (0.1f * mix) * interval;
        actor->torso_yaw = actor->torso_yaw * (1.0f - amount) + target * amount;
    }
    {
        f32 x_square = scratch.local.lanes[0] * scratch.local.lanes[0];
        f32 z_square = scratch.local.lanes[2] * scratch.local.lanes[2];
        radius = sqrt_v(x_square + z_square);
    }
    if (radius <= 0.0f)
        goto raw_pitch_1;
    radius = scratch.local.lanes[1] / radius;
    goto clamp_pitch_1;
raw_pitch_1:
    radius = scratch.local.lanes[1];
clamp_pitch_1:
    radius = facing_clamp(radius, 1.0f, -0.3f);
    pitch = -0.2617994f * radius;
    if (reset)
        amount = 1.0f;
    else
        amount = (0.1f * mix) * interval;
    actor->torso_pitch = actor->torso_pitch * (1.0f - amount) + pitch * amount;
    motion_float_angles_to_quaternion(&scratch.rotation, scratch.angle.pitch, actor->torso_yaw, scratch.angle.roll);
    lerp_motion_quaternion_shortest_arc(mix, &joint->rotation, &joint->rotation, &scratch.rotation);
    write_motion_matrix_from_quaternion(&joint->basis, &joint->rotation, &joint->translation);
    save_vu_matrix_and_load_optional(&scratch.saved_basis);
    apply_quaternion_transform_to_vu_matrix(&joint->rotation, &rig->resource->local[actor->map->lower_joint].translation);
    invert_affine_matrix_or_current_vu_transform(0);
    {
        FacingVector *destination;
        const FacingVector *source = &scratch.aim;
        destination = &scratch.local;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            vmulax.xyzw acc, vf28, vf1x
            vmadday.xyzw acc, vf29, vf1y
            vmaddaz.xyzw acc, vf30, vf1z
            vmaddw.xyzw vf1, vf31, vf0w
            sqc2 vf1, 0(destination)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }

    {
        const FacingMap *map = actor->map;
        s32 index = map->lower_joint;
        mix = actor->blend - 0.5f;
        joint = rig->joint[index];
        mix = 2.0f * lower_half_weight(mix);
    }
    target = MEM_CopySq_0011f680(scratch.local.lanes[0], scratch.local.lanes[2]);
    delta = actor->hips_yaw - target;
    delta = facing_abs(delta);
    if (delta < 4.0142574f) {
        target = facing_clamp(target, 0.6981317f, -0.6981317f);
        if (reset)
            amount = 1.0f;
        else
            amount = (0.1f * mix) * interval;
        actor->hips_yaw = actor->hips_yaw * (1.0f - amount) + target * amount;
    }
    {
        f32 x_square = scratch.local.lanes[0] * scratch.local.lanes[0];
        f32 z_square = scratch.local.lanes[2] * scratch.local.lanes[2];
        radius = sqrt_v(x_square + z_square);
    }
    if (radius <= 0.0f)
        goto raw_pitch_2;
    radius = scratch.local.lanes[1] / radius;
    goto clamp_pitch_2;
raw_pitch_2:
    radius = scratch.local.lanes[1];
clamp_pitch_2:
    radius = facing_clamp(radius, 1.0f, -0.3f);
    pitch = -0.6981317f * radius;
    if (reset)
        amount = 1.0f;
    else
        amount = (0.1f * mix) * interval;
    actor->hips_pitch = actor->hips_pitch * (1.0f - amount) + pitch * amount;
    motion_quaternion_to_euler_angles(&scratch.angle.pitch, &scratch.angle.yaw, &scratch.angle.roll, &joint->rotation);
    motion_float_angles_to_quaternion(&scratch.rotation, actor->hips_pitch, actor->hips_yaw, scratch.angle.roll);
    lerp_motion_quaternion_shortest_arc(mix, &joint->rotation, &joint->rotation, &scratch.rotation);
    write_motion_matrix_from_quaternion(&joint->basis, &joint->rotation, &joint->translation);
}
