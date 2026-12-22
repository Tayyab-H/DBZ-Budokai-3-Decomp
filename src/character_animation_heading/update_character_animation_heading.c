#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 alignment; f32 v[4]; } HeadingVector;
typedef struct {
    u8 unused00[8];
    u32 part_addresses[257];
    s32 part_index;
} HeadingModel;
typedef struct HeadingActor HeadingActor;
struct HeadingActor {
    u8 unused0000[0x40];
    HeadingVector position;
    u8 unused0050[0x30];
    HeadingVector alternate_position;
    u8 unused0090[0xAF8];
    const HeadingModel *model;
    u8 unused0B8C[0x110];
    f32 turn_scale;
    u8 unused0CA0[0xC];
    s16 action;
    u8 unused0CAE[0x6A6];
    HeadingActor *linked;
    u8 unused1358[0x44C];
    u32 heading;
    u8 unused17A8[4];
    u32 to_opponent;
};
typedef char HeadingOffsetCheck[
    (offsetof(HeadingActor, alternate_position) == 0x80 &&
     offsetof(HeadingActor, model) == 0xB88 &&
     offsetof(HeadingActor, turn_scale) == 0xC9C &&
     offsetof(HeadingActor, action) == 0xCAC &&
     offsetof(HeadingActor, linked) == 0x1354 &&
     offsetof(HeadingActor, heading) == 0x17A4 &&
     offsetof(HeadingActor, to_opponent) == 0x17AC &&
     offsetof(HeadingModel, part_index) == 0x40C) ? 1 : -1];

extern u8 *D_00470570;
extern f32 MEM_CopySq_0011f680(f32 y, f32 x);
extern void save_vu_matrix_and_load_optional(const void *);
extern void initialize_identity_matrix(void *);
extern void rotate_vu_matrix_xz_basis(f32 radians);

static inline s32 centered_heading(u32 turn)
{
    return (s32)((((turn + 0x7FFFu) + 1u) & 0xFFFFu) * 2u) - 0x8000 - 0x7FFF;
}

void update_character_animation_heading(f32 amount, void *animation_state, s32 skip_pivot_compensation)
{
    HeadingActor *actor = animation_state;
    const s32 no_pivot = skip_pivot_compensation;
    HeadingVector rotated, original, direction, origin, opponent_origin;
    const HeadingModel *model = actor->model;
    s32 index = model->part_index;
    s32 reverse = 0;
    u32 selected;
    HeadingActor *linked;
    f32 time_scale, radians;
    u32 target_turn, relative_turn;

    if (index < 0)
        selected = 0;
    else
        selected = model->part_addresses[(u32)index];
    {
    const HeadingVector *pivot = (const HeadingVector *)(selected + 0x50u);
    linked = actor->linked;
    if (linked == 0)
        return;
    if (amount < 0.0f) {
        reverse = 1;
        amount = -amount;
    }
    time_scale = *(f32 *)(D_00470570 + 0x88F0) * actor->turn_scale;
    if (time_scale <= 0.0f)
        return;
    {
        f32 distance_from_one = amount - 1.0f;
        f32 distance_squared = distance_from_one * distance_from_one;
        f32 rate_from_one = time_scale - 1.0f;
        amount *= 1.0f + distance_squared * rate_from_one;
    }
    {
    const s32 action = actor->action;
    if (action == 0x14) goto actor_near;
    if (action == 0xE) goto actor_near;
    if (action == 0xD) goto actor_near;
    if (action == 0xB) goto actor_near;
    if (action == 9) goto actor_near;
    if (action == 4) goto actor_near;
    if (action == 3) goto actor_near;
    if (action == 2) goto actor_near;
    if (action == 1) goto actor_near;
    switch (action) { case 0: goto actor_near; default: goto actor_far; }
actor_near:
    {
        HeadingVector *out = &origin;
        const HeadingVector *from = &actor->position;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(from)
            sqc2 vf1, 0(out)
        }
    }
    goto actor_done;
actor_far:
    {
        HeadingVector *out = &origin;
        const HeadingVector *from = &actor->alternate_position;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(from)
            sqc2 vf1, 0(out)
        }
    }
actor_done:
    ;
    }
    {
    const s32 action = linked->action;
    if (action == 0x14) goto linked_near;
    if (action == 0xE) goto linked_near;
    if (action == 0xD) goto linked_near;
    if (action == 0xB) goto linked_near;
    if (action == 9) goto linked_near;
    if (action == 4) goto linked_near;
    if (action == 3) goto linked_near;
    if (action == 2) goto linked_near;
    if (action == 1) goto linked_near;
    switch (action) { case 0: goto linked_near; default: goto linked_far; }
linked_near:
    {
        HeadingVector *out = &opponent_origin;
        const HeadingVector *from = &linked->position;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(from)
            sqc2 vf1, 0(out)
        }
    }
    goto linked_done;
linked_far:
    {
        HeadingVector *out = &opponent_origin;
        const HeadingVector *from = &linked->alternate_position;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(from)
            sqc2 vf1, 0(out)
        }
    }
linked_done:
    ;
    }
    {
        HeadingVector *out = &direction;
        const HeadingVector *to = &opponent_origin;
        const HeadingVector *from = &origin;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(to)
            lqc2 vf2, 0(from)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
    }
    target_turn = (u32)(s32)(65536.0f * (MEM_CopySq_0011f680(direction.v[0], direction.v[2]) / 6.2831855f));
    actor->to_opponent = (target_turn - actor->heading) & 0xFFFFu;
    if (reverse)
        target_turn = ((target_turn + 0x7FFFu) + 1u) & 0xFFFFu;
    if (amount <= 0.0f)
        return;

    relative_turn = (target_turn - actor->heading) & 0xFFFFu;
    {
        f32 old_ratio = (f32)centered_heading(actor->heading) / 65535.0f;
        f32 delta_ratio;
        f32 old_radians = 3.1415927f * old_ratio;
        delta_ratio = (f32)centered_heading(relative_turn) / 65535.0f;
        radians = old_radians + (3.1415927f * delta_ratio) * amount;
    }
    if (!no_pivot) {
        save_vu_matrix_and_load_optional(0);
        initialize_identity_matrix(0);
        rotate_vu_matrix_xz_basis(3.1415927f * ((f32)centered_heading(actor->heading) / 65535.0f));
        {
            HeadingVector *out = &original;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(pivot)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(out)
            }
        }
        initialize_identity_matrix(0);
        { f32 pivot_delta_radians = 3.1415927f * ((f32)centered_heading(relative_turn) / 65535.0f);
          rotate_vu_matrix_xz_basis(pivot_delta_radians * amount); }
        {
            HeadingVector *out = &rotated;
            const HeadingVector *in = &original;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(in)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(out)
            }
        }
        {
            HeadingVector *out = &rotated;
            const HeadingVector *in = &original;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(out)
                lqc2 vf2, 0(in)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(out)
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
        }
        {
            HeadingVector *out = &actor->position;
            const HeadingVector *in = &rotated;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(out)
                lqc2 vf2, 0(in)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        }
    }
    actor->heading = (u32)(s32)(65536.0f * (radians / 6.2831855f));
    }
}