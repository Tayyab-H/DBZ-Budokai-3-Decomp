#include "m2c_prelude.h"
#include "vu_matrix_state.h"
#include "render_state_helpers.h"
#include <stdint.h>

typedef union TrailVector {
    u128 alignment;
    f32 f[4];
    u32 word[4];
} TrailVector;

typedef struct TrailEffect {
    u32 slot;
    u8 opaque_04[8];
    u32 flags;
    u32 opaque_10;
    s32 segments;
    u8 opaque_18[0xC];
    f32 duration;
    f32 radius;
    f32 speed;
    f32 thickness_speed;
    f32 outer_increment[3];
    f32 screen_offset1;
    f32 screen_offset2;
} TrailEffect;

typedef struct TrailTask {
    u8 opaque_00[0x14];
    f32 time;
    f32 cycle;
    s16 actor_index;
    u8 opaque_1e[2];
    TrailEffect effect;
} TrailTask;

typedef struct TrailMotionSlot {
    TrailVector position;
    u8 opaque_10[0x10];
    TrailVector direction;
    u8 opaque_30[0x10];
    TrailVector render_position;
    f32 matrix[4][4];
    f32 colour, radius_a, radius_b;
    u8 opaque_9c[0x10];
    f32 offset_a, offset_b, opacity_a, opacity_b, opacity_c;
} TrailMotionSlot;

typedef struct TrailFrame {
    TrailVector projected_b;
    TrailVector projected_a;
    TrailVector motion_delta;
    TrailVector offset;
    TrailVector radii;
    TrailVector origin;
    TrailVector uv_b;
    TrailVector uv_a;
    TrailVector world_b;
    TrailVector world_a;
    TrailVector vertex_b;
    TrailVector vertex_a;
} TrailFrame;

typedef struct TrailSceneState {
    u8 opaque_00[0x88EC];
    s32 paused;
    f32 tick_rate;
    u8 opaque_88f4[0x28];
    f32 camera_weight;
    u8 opaque_8920[0x192];
    s8 camera_active;
    s8 camera_actor;
} TrailSceneState;

extern const TrailVector D_0044B990[], D_0044B9A0[], D_0044B9B0[];
extern const TrailVector D_0044B9C0[], D_0044B9D0[], D_0044B9E0[];
extern const f32 D_0047CA50[], D_0047CA54[], D_0047CA7C[];
extern const u8 D_00459390[];
extern TrailMotionSlot D_0058A090[];
extern u8 *D_0046FDCC;
extern TrailSceneState *D_00470570;
extern u32 D_0046FD18;
extern s8 D_004703F4;
extern f32 D_0047040C, D_00470410;

extern void FUN_0020b360(void *);
extern void FUN_00134690(s32, u32, const void *, s32, u64, s32);
extern void FUN_00135f10(const void *, const void *);
extern s32 allocate_16byte_aligned_block(s32);
extern int enqueue_dma_transfer(u32,u32,u32,u32,u32,u32,u32,u32);
extern void queue_zbuf_register_update(u32,u32);
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);
extern void flush_render_packet_batch(void);
extern void set_render_dispatch_mode(s32);
extern void emit_render_packet_state(s32);
extern void prepare_dual_context_records(s32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32,f32 *,const f32 *);

static inline s32 trail_scene_paused(void)
{
    TrailSceneState *scene = D_00470570;
    if (scene != 0)
        return scene->paused;
    return 0;
}

void FUN_00210240(TrailTask *task)
{
    TrailFrame frame;
    TrailEffect *effect = &task->effect;
    TrailMotionSlot *slot;
    u32 index;
    TrailMotionSlot *slots = D_0058A090;
    u32 flags;
    u32 dma;
    index = (u32)effect->slot;
    flags = effect->flags;
    index *= 3;
    index <<= 6;
    slot = (TrailMotionSlot *)((uintptr_t)slots + index);
    if ((flags & 2u) != 0 && !(task->time < effect->duration)) {
        effect->flags = flags & ~2u;
        task->cycle -= effect->duration;
    }
    dma = *(u32 *)(D_0046FDCC + 0x70);
    if (dma == 0)
        return;
    enqueue_dma_transfer(0,1,1,0,0,dma & 0x0fffffffu,6,0);
    if ((effect->flags & 2u) == 0) {
        u32 render_token;
        f32 *sine;
        f32 *cosine;
        s32 count;
        u32 phase;
        s32 point;
        s32 step;
        s32 pass;
        {
            const u128 *src = &D_0044B990->alignment;
            u128 *dst = &frame.vertex_a.alignment;
            u128 quad = *src;
            *dst = quad;
        }
        {
            const u128 *src = &D_0044B9A0->alignment;
            u128 *dst = &frame.vertex_b.alignment;
            u128 quad = *src;
            *dst = quad;
        }
        {
            const u128 *src = &D_0044B9B0->alignment;
            u128 *dst = &frame.world_a.alignment;
            u128 quad = *src;
            *dst = quad;
        }
        {
            const u128 *src = &D_0044B9C0->alignment;
            u128 *dst = &frame.world_b.alignment;
            u128 quad = *src;
            *dst = quad;
        }
        {
            const u128 *src = &D_0044B9D0->alignment;
            u128 *dst = &frame.uv_a.alignment;
            u128 quad = *src;
            *dst = quad;
        }
        {
            const u128 *src = &D_0044B9E0->alignment;
            u128 *dst = &frame.uv_b.alignment;
            u128 quad = *src;
            *dst = quad;
        }
        render_token = D_0046FD18;
        frame.origin.f[0] = slot->render_position.f[0];
        frame.origin.f[1] = slot->render_position.f[1];
        frame.origin.f[2] = slot->render_position.f[2];
        frame.origin.f[3] = slot->colour;
        FUN_0020b360(task);
        push_vu_register_state(0);
        transform_vectors_with_vu_matrix(slot->matrix);
        queue_zbuf_register_update(2, 1);
        if ((effect->flags & 8u) != 0) {
            update_render_state_token_pair(2, (D_0046FD18 & 0xfff9ffffu) | 0x20000u);
        }
        sine = (f32 *)(uintptr_t)(u32)allocate_16byte_aligned_block((s32)(((u32)effect->segments + 1u) * 8u));
        {
            f32 n;
            f32 angle;
            count = effect->segments;
            n = (f32)count;
            angle = 360.0f / n;
            phase = 0;
            cosine = sine + count + 1;
            step = (s16)(s32)((32768.0f * angle) / 180.0f);
            point = 0;
        }
        goto test_angles;
angles:
        lookup_phase_sine_cosine(phase, &sine[(u32)point], &cosine[(u32)point]);
        phase += (u32)step;
        ++point;
test_angles:
        if (point < effect->segments)
            goto angles;
        sine[(u32)point] = sine[0];
        cosine[(u32)point] = cosine[0];
        frame.radii.f[0] = 0.01f;
        frame.radii.f[1] = frame.radii.f[0] + effect->outer_increment[0];
        frame.radii.f[2] = frame.radii.f[1] + effect->outer_increment[1];
        frame.radii.f[3] = frame.radii.f[2] + effect->outer_increment[2];
        frame.offset.word[0] = 0;
        frame.offset.f[1] = effect->screen_offset1;
        frame.offset.f[2] = effect->screen_offset2;
        frame.offset.word[3] = 0;
        set_render_dispatch_mode(1);
        pass = 0;
        goto test_pass;
pass_begin:
        if (pass != 0)
            emit_render_packet_state(1);
        else
            FUN_00134690(1, 0x924u, &frame.origin, -1, 0x44u, 5);
        point = 0;
        goto test_points;
points:
        {
            f32 x = sine[(u32)point];
            f32 y = cosine[(u32)point];
            f32 ax;
            f32 ay;
            f32 za;
            f32 zb;

            frame.vertex_a.f[0] = x * frame.radii.f[pass];
            frame.vertex_a.f[1] = y * frame.radii.f[pass];
            frame.vertex_b.f[0] = x * frame.radii.f[pass + 1];
            frame.vertex_b.f[1] = y * frame.radii.f[pass + 1];
            {
                TrailVector *destination = &frame.world_a;
                TrailVector *source = &frame.vertex_a;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    vmulax.xyzw ACC, vf28, vf1x
                    vmadday.xyzw ACC, vf29, vf1y
                    vmaddaz.xyzw ACC, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(destination)
                }
            }
            {
                TrailVector *destination = &frame.world_b;
                TrailVector *source = &frame.vertex_b;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    vmulax.xyzw ACC, vf28, vf1x
                    vmadday.xyzw ACC, vf29, vf1y
                    vmaddaz.xyzw ACC, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(destination)
                }
            }
            save_vu_matrix_and_load_optional(D_00459390);
            {
                TrailVector *destination = &frame.projected_a;
                TrailVector *source = &frame.world_a;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    vmulax.xyzw ACC, vf28, vf1x
                    vmadday.xyzw ACC, vf29, vf1y
                    vmaddaz.xyzw ACC, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(destination)
                    vmove.xyzw vf28, vf24
                    vmove.xyzw vf29, vf25
                    vmove.xyzw vf30, vf26
                    vmove.xyzw vf31, vf27
                }
            }
            za = frame.projected_a.f[2];
            if (0.0f != za)
                za = *D_0047CA7C / za;
            ax = za * (frame.projected_a.f[0] * *D_0047CA50) + (0.5f * D_0047040C);
            ay = za * (frame.projected_a.f[1] * *D_0047CA54) + (0.5f * D_00470410);
            save_vu_matrix_and_load_optional(D_00459390);
            {
                TrailVector *destination = &frame.projected_b;
                TrailVector *source = &frame.world_b;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    vmulax.xyzw ACC, vf28, vf1x
                    vmadday.xyzw ACC, vf29, vf1y
                    vmaddaz.xyzw ACC, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(destination)
                    vmove.xyzw vf28, vf24
                    vmove.xyzw vf29, vf25
                    vmove.xyzw vf30, vf26
                    vmove.xyzw vf31, vf27
                }
            }
            zb = frame.projected_b.f[2];
            if (0.0f != zb)
                zb = *D_0047CA7C / zb;
            {
                f32 px = zb * (frame.projected_b.f[0] * *D_0047CA50) + (0.5f * D_0047040C);
                f32 py = zb * (frame.projected_b.f[1] * *D_0047CA54) + (0.5f * D_00470410);
                frame.uv_a.f[0] = 0.003f + (ax + x * frame.offset.f[pass]) / D_0047040C;
                frame.uv_a.f[1] = 0.003f + (ay + y * frame.offset.f[pass]) / D_00470410;
                frame.uv_b.f[0] = 0.003f + (px + x * frame.offset.f[pass + 1]) / D_0047040C;
                frame.uv_b.f[1] = 0.003f + (py + y * frame.offset.f[pass + 1]) / D_00470410;
            }
            FUN_00135f10(&frame.vertex_a, &frame.uv_a);
            FUN_00135f10(&frame.vertex_b, &frame.uv_b);
            ++point;
        }
test_points:
        if (point < effect->segments + 1)
            goto points;
        ++pass;
test_pass:
        if (pass < 3)
            goto pass_begin;
        flush_render_packet_batch();
        set_render_dispatch_mode(0);
        pop_vu_register_states(1);
        queue_zbuf_register_update(2, 0);
        update_render_state_token_pair(2, render_token);
        if (trail_scene_paused() == 0) {
            s32 actor = task->actor_index;
            s32 owner_is_current;
            s32 active;
            const TrailSceneState *scene;
            scene = D_00470570;
            if (scene != 0) {
                active = 0;
                if (scene->camera_active != 0 && !(scene->camera_weight <= 0.0f))
                    active = 1;
                owner_is_current = active != 0 ? 1 : 0;
            } else {
                owner_is_current = 0;
            }

            if (owner_is_current != 0) {
                s32 camera_actor;
                scene = D_00470570;
                if (scene != 0) {
                    active = 0;
                    if (scene->camera_active != 0 && !(scene->camera_weight <= 0.0f))
                        active = 1;
                    camera_actor = active != 0 ? D_00470570->camera_actor : -1;
                } else {
                    camera_actor = -1;
                }
                if (actor == camera_actor) {
                    owner_is_current = 1;
                    goto owner_test;
                }
            }
            owner_is_current = 0;
owner_test:
            if (owner_is_current == 0) {
            f32 fraction = task->time / task->cycle;
            void *matrix;
            f32 first_rate, second_rate, third_rate;
            const TrailSceneState *tick_scene;
            tick_scene = D_00470570;
            if (tick_scene != 0)
                first_rate = tick_scene->tick_rate;
            else
                first_rate = D_004703F4 != 3 ? 1.0f : 1.2f;
            effect->outer_increment[0] += effect->thickness_speed * first_rate;
            tick_scene = D_00470570;
            if (tick_scene != 0)
                second_rate = tick_scene->tick_rate;
            else
                second_rate = D_004703F4 != 3 ? 1.0f : 1.2f;
            effect->outer_increment[1] += effect->thickness_speed * second_rate;
            tick_scene = D_00470570;
            if (tick_scene != 0)
                third_rate = tick_scene->tick_rate;
            else
                third_rate = D_004703F4 != 3 ? 1.0f : 1.2f;
            effect->outer_increment[2] += effect->thickness_speed * third_rate;
            if (effect->outer_increment[0] < 0.0f)
                effect->outer_increment[0] = 0.0f;
            if (effect->outer_increment[1] < 0.0f)
                effect->outer_increment[1] = 0.0f;
            if (effect->outer_increment[2] < 0.0f)
                effect->outer_increment[2] = 0.0f;
            if (fraction <= 0.5f) {
                slot->colour = slot->opacity_a * (1.0f - 2.0f * fraction) + 2.0f * (slot->opacity_b * fraction);
            } else {
                slot->colour = slot->opacity_b * (2.0f * (1.0f - fraction)) + slot->opacity_c * (2.0f * fraction - 1.0f);
            }
            scale_normalize_xyz_copy_and_return_length(effect->speed, frame.motion_delta.f, slot->direction.f);
            {
                TrailVector *delta = &frame.motion_delta;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(slot)
                    lqc2 vf2, 0(delta)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(slot)
                }
            }
            matrix = ((TrailMotionSlot *)((uintptr_t)D_0058A090 + (u32)effect->slot * 0xc0u))->matrix;
            save_vu_matrix_and_load_optional(matrix);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf31, 0(slot)
                sqc2 vf28, 0(matrix)
                sqc2 vf29, 0x10(matrix)
                sqc2 vf30, 0x20(matrix)
                sqc2 vf31, 0x30(matrix)
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
            }
        }
    }
    prepare_dual_context_records(0);
}

