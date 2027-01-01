#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 quad; f32 f[4]; } RenderVector;

typedef struct {
    s32 slot;
    u8 pad04[8];
    s32 flags;
    u8 pad10[0x14];
    f32 wait_threshold;
    u8 pad28[4];
    f32 motion_step;
    u8 pad30[0x18];
    f32 grid_width;
    f32 grid_frequency, grid_strength, grid_delay;
} GridEffect;
typedef struct {
    u8 before_age[0x14];
    f32 age, lifetime;
    s16 owner;
    u8 pad1E[2];
    GridEffect effect;
} GridTask;
typedef struct {
    RenderVector position;
    u8 pad10[0x10];
    RenderVector direction;
    u8 pad30[0x10];
    RenderVector color;
    f32 matrix[4][4];
    f32 width;
    u8 pad94[0x20];
    f32 initial_width, middle_width, final_width;
} GridSlot;
typedef struct { u8 before_packet[0x70]; u32 packet; } GridDmaState;
typedef struct {
    u8 before_pause[0x88EC];
    s32 paused;
    u8 before_fade[0x2C];
    f32 fade;
    u8 before_owner[0x192];
    s8 owner_gate, gated_owner;
} GridClock;
typedef struct {
    RenderVector projected_other, projected_bottom, projected_top;
    RenderVector movement, tint;
    RenderVector previous_uv[8], previous_position[8];
    RenderVector uv, transformed, origin, position;
} GridScratch;
typedef char GridLayoutCheck[(sizeof(GridSlot) == 0xC0 &&
                              offsetof(GridTask, effect) == 0x20 &&
                              offsetof(GridClock, gated_owner) == 0x8AB3 &&
                              sizeof(GridScratch) == 0x190) ? 1 : -1];

extern GridSlot D_0058A090[];
extern GridDmaState *D_0046FDCC;
extern GridClock *D_00470570;
extern s32 D_0046FD18;
extern const RenderVector D_0044B9F0;
extern const f32 D_00459390[4][4];
extern f32 D_0047040C, D_00470410;
extern f32 D_0047CA50[], D_0047CA54[], D_0047CA7C[];

extern void FUN_0020d7c0(void);
extern s32 enqueue_dma_transfer(u32,u32,u32,u32,u32,u32,u32,u32);
extern void FUN_0020b360(GridTask *);
extern void push_vu_register_state(s32);
extern void pop_vu_register_states(s32);
extern void transform_vectors_with_vu_matrix(const f32 [4][4]);
extern void queue_zbuf_register_update(s32, s32);
extern void update_render_state_token_pair(s32, s32);
extern void FUN_00134690(s32, u32, const RenderVector *, u32, u64, s32);
extern void FUN_0020b1c0(const RenderVector *, RenderVector *, GridTask *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void FUN_00135f10(const void *, const void *);
extern void emit_render_packet_state(s32);
extern void flush_render_packet_batch(void);
extern void prepare_dual_context_records(s32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, const f32 *);

static inline void project_grid_uv(RenderVector *uv, const RenderVector *projected)
{
    f32 inverse_z = projected->f[2];
    f32 x_scale,numerator_x,y_scale,numerator_y;
    if (inverse_z != 0.0f) {
        inverse_z = D_0047CA7C[0] / inverse_z;
    }
    x_scale = projected->f[0] * D_0047CA50[0];
    {f32 x_inverse=inverse_z; x_inverse *= x_scale; numerator_x = x_inverse + 0.5f * D_0047040C;}
    y_scale = projected->f[1] * D_0047CA54[0];
    inverse_z *= y_scale; numerator_y = inverse_z + 0.5f * D_00470410;
    uv->f[0] = 0.003f + numerator_x / D_0047040C;
    uv->f[1] = 0.003f + numerator_y / D_00470410;
}

void FUN_0020f970(GridTask *task)
{
    GridScratch scratch;
    GridEffect *effect = &task->effect;
    GridSlot *slot = &D_0058A090[effect->slot];
    s32 col, row, batches;
    s32 state_token;
    f32 step, half_width;

    if ((effect->flags & 2) && !(task->age < effect->wait_threshold)) {
        effect->flags &= ~2;
        task->lifetime -= effect->wait_threshold;
    }
    if (D_0046FDCC->packet == 0)
        return;

    FUN_0020d7c0();
    enqueue_dma_transfer(0, 1, 1, 0, 0, D_0046FDCC->packet & 0x0fffffffu, 6, 0);
    if (!(effect->flags & 2)) {
        scratch.uv = D_0044B9F0;
        batches = 0;
        step = effect->grid_width / 7.0f;
        state_token = D_0046FD18;
        scratch.tint.f[0] = slot->color.f[0];
        scratch.tint.f[1] = slot->color.f[1];
        scratch.tint.f[2] = slot->color.f[2];
        scratch.tint.f[3] = slot->width;
        FUN_0020b360(task);
        push_vu_register_state(0);
        transform_vectors_with_vu_matrix(slot->matrix);
        queue_zbuf_register_update(2, 1);
        if (effect->flags & 8)
            update_render_state_token_pair(2, (D_0046FD18 & ~0x60000) | 0x20000);
        FUN_00134690(1, 0x924, &scratch.tint, (u32)-1, 0x44, 5);
        {
            RenderVector *position = &scratch.position;
            /* VU0 macro code */
            asm volatile {
                sqc2 vf0, 0(position)
            }
        }
        {
            RenderVector *origin = &scratch.origin;
            /* VU0 macro code */
            asm volatile {
                sqc2 vf0, 0(origin)
            }
        }
        { half_width=(7.0f*step)/2.0f; scratch.position.f[2]=0.0f; scratch.position.f[1]=half_width; scratch.position.f[0]=-half_width; scratch.position.f[3]=1.0f; } row=0;
        goto test_row;
    row_body:
        col = 0;
        goto test_col;
    col_body:
        if (row == 0) {
            FUN_0020b1c0(&scratch.origin, &scratch.position, task);
            {
                {
                    RenderVector *destination = &scratch.transformed;
                    const RenderVector *source = &scratch.position;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(source)
                        vmulax.xyzw acc, vf28, vf1x
                        vmadday.xyzw acc, vf29, vf1y
                        vmaddaz.xyzw acc, vf30, vf1z
                        vmaddw.xyzw vf1, vf31, vf0w
                        sqc2 vf1, 0(destination)
                    }
                }
                save_vu_matrix_and_load_optional(D_00459390);
                {
                    RenderVector *destination = &scratch.projected_top;
                    const RenderVector *source = &scratch.transformed;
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
                project_grid_uv(&scratch.uv, &scratch.projected_top);
                FUN_00135f10(&scratch.position, &scratch.uv);
            }
            scratch.position.f[1] -= step;
            FUN_0020b1c0(&scratch.origin, &scratch.position, task);
            {
                {
                    RenderVector *destination = &scratch.transformed;
                    const RenderVector *source = &scratch.position;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(source)
                        vmulax.xyzw acc, vf28, vf1x
                        vmadday.xyzw acc, vf29, vf1y
                        vmaddaz.xyzw acc, vf30, vf1z
                        vmaddw.xyzw vf1, vf31, vf0w
                        sqc2 vf1, 0(destination)
                    }
                }
                save_vu_matrix_and_load_optional(D_00459390);
                {
                    RenderVector *destination = &scratch.projected_bottom;
                    const RenderVector *source = &scratch.transformed;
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
                project_grid_uv(&scratch.uv, &scratch.projected_bottom);
                FUN_00135f10(&scratch.position, &scratch.uv);
            }
            {
                RenderVector *destination = &scratch.previous_position[(u32)col];
                const RenderVector *source = &scratch.position;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    sqc2 vf1, 0(destination)
                }
            }
            {
                RenderVector *destination = &scratch.previous_uv[(u32)col];
                const RenderVector *source = &scratch.uv;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    sqc2 vf1, 0(destination)
                }
            }
            scratch.position.f[0] += step;
            scratch.position.f[1] += step;
        } else {
            FUN_00135f10(&scratch.previous_position[(u32)col], &scratch.previous_uv[(u32)col]);
            {
                RenderVector *destination = &scratch.position;
                const RenderVector *source = &scratch.previous_position[(u32)col];
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    sqc2 vf1, 0(destination)
                }
            }
            scratch.position.f[1] -= step;
            FUN_0020b1c0(&scratch.origin, &scratch.position, task);
            {
                {
                    RenderVector *destination = &scratch.transformed;
                    const RenderVector *source = &scratch.position;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(source)
                        vmulax.xyzw acc, vf28, vf1x
                        vmadday.xyzw acc, vf29, vf1y
                        vmaddaz.xyzw acc, vf30, vf1z
                        vmaddw.xyzw vf1, vf31, vf0w
                        sqc2 vf1, 0(destination)
                    }
                }
                save_vu_matrix_and_load_optional(D_00459390);
                {
                    RenderVector *destination = &scratch.projected_other;
                    const RenderVector *source = &scratch.transformed;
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
                project_grid_uv(&scratch.uv, &scratch.projected_other);
                FUN_00135f10(&scratch.position, &scratch.uv);
            }
            {
                RenderVector *destination = &scratch.previous_position[(u32)col];
                const RenderVector *source = &scratch.position;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    sqc2 vf1, 0(destination)
                }
            }
            {
                RenderVector *destination = &scratch.previous_uv[(u32)col];
                const RenderVector *source = &scratch.uv;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    sqc2 vf1, 0(destination)
                }
            }
        }
        ++col;
    test_col:
        if (col <= (8 - 1))
            goto col_body;
        if (batches != 7) {
            emit_render_packet_state(1);
            ++batches;
        } else {
            flush_render_packet_batch();
        }
        ++row;
    test_row:
        if (row <= (8 - 1))
            goto row_body;
        pop_vu_register_states(1);
        queue_zbuf_register_update(2, 0);
        update_render_state_token_pair(2, state_token);

        {
            const GridClock *clock = D_00470570;
            s32 paused;
            if (clock != NULL)
                paused = clock->paused;
            else
                paused = 0;
            if (paused == 0) {
                s32 owner;
                s32 gate_open;
                s32 is_fading;
                const GridClock *clock;
                owner = task->owner;
                clock = D_00470570;
                if (clock != NULL) {
                    is_fading = 0;
                    if (clock->owner_gate != 0 && !(clock->fade <= 0.0f))
                        is_fading = 1;
                    gate_open = is_fading != 0 ? 1 : 0;
                } else {
                    gate_open = 0;
                }
                if (gate_open != 0) {
                    s32 gated_owner;
                    clock = D_00470570;
                    if (clock != NULL) {
                        is_fading = 0;
                        if (clock->owner_gate != 0 && !(clock->fade <= 0.0f))
                            is_fading = 1;
                        gated_owner = is_fading != 0 ? D_00470570->gated_owner : -1;
                    } else {
                        gated_owner = -1;
                    }
                    if (owner == gated_owner) {
                        gate_open = 1;
                        goto owner_test;
                    }
                }
                gate_open = 0;
owner_test:
                if (gate_open == 0) {
                f32 phase = task->age / task->lifetime;
                f32 (*matrix)[4];
                if (phase <= 0.5f) {
                    slot->width = slot->initial_width * (1.0f - (2.0f * phase)) +
                                  (slot->middle_width * phase) * 2.0f;
                } else {
                    slot->width = slot->middle_width * (2.0f * (1.0f - phase)) +
                                  slot->final_width * ((2.0f * phase) - 1.0f);
                }
                scale_normalize_xyz_copy_and_return_length(effect->motion_step, scratch.movement.f, slot->direction.f);
                {
                    RenderVector *position = &slot->position;
                    const RenderVector *movement = &scratch.movement;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(position)
                        lqc2 vf2, 0(movement)
                        vadd.xyz vf1, vf1, vf2
                        sqc2 vf1, 0(position)
                    }
                }
                matrix = D_0058A090[effect->slot].matrix;
                save_vu_matrix_and_load_optional(matrix);
                {
                    const RenderVector *position = &slot->position;
                    f32 *matrix_rows = matrix[0];
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf31, 0(position)
                        sqc2 vf28, 0(matrix_rows)
                        sqc2 vf29, 0x10(matrix_rows)
                        sqc2 vf30, 0x20(matrix_rows)
                        sqc2 vf31, 0x30(matrix_rows)
                        vmove.xyzw vf28, vf24
                        vmove.xyzw vf29, vf25
                        vmove.xyzw vf30, vf26
                        vmove.xyzw vf31, vf27
                    }
                }
                }
            }
        }
    }
    prepare_dual_context_records(0);
}
