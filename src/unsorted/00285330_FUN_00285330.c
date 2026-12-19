#include "m2c_prelude.h"
#include <stddef.h>

typedef struct StageAnimationOwner StageAnimationOwner;
typedef struct {
    u8 pad00[0x30];
    s32 slot;
} StageMovieControl;

typedef union {
    u128 alignment;
    struct { f32 x, y, z, w; } v;
} VuVector;

extern const VuVector D_003F0800[4];
extern s32 build_sofdec_frame_transfer_packet(s32 slot);
extern void prepare_dual_context_records(u32 selector);
extern s32 push_vu_register_state(const void *context);
extern s32 pop_vu_register_states(u32 count);
extern void compose_vu_translation_from_three_axes(f32 x, f32 y, f32 z);
extern void FUN_0013b500(s32 flags);
extern void FUN_00285950(u8 *owner, s16 mode);
extern void FUN_00284f10(StageAnimationOwner *owner);

void FUN_00285330(StageAnimationOwner *owner)
{
    VuVector offset;
    u8 *const state = (u8 *)owner;
    u8 *row;
    s32 slot, delay, transfer;

    if (state[0x262] != 2)
        return;
    slot = (*(StageMovieControl **)(state + 0x230))->slot;
    if (slot < 0)
        return;

    transfer = build_sofdec_frame_transfer_packet(slot);
    switch (transfer) {
    case 1:
        delay = state[0x263];
        if (delay < 2) {
            state[0x263] = delay + 1;
            return;
        }
        break;
    case 2:
        delay = state[0x263];
        if (delay <= 0)
            return;
        if (delay == 1) {
            state[0x263] = 2;
            return;
        }
        break;
    default:
        return;
    }

    prepare_dual_context_records(2);
    row = state + state[0x260] * 12 + 0x44;
    push_vu_register_state(D_003F0800);
    compose_vu_translation_from_three_axes(0.0f, 460.0f, -4000.0f);
    FUN_0013b500(0x1600);
    compose_vu_translation_from_three_axes(0.0f, 0.0f, 1360.0f);
    {
        VuVector *vector = &offset;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf31, 0(vector)
        }
    }

    offset.v.z += 4000.0f;
    offset.v.z *= 2.0f;
    offset.v.z -= 3992.0f;
    {
        const VuVector *basis = D_003F0800;
        /* VU0 macro code */
        asm {
            lqc2 vf28, 0(basis)
            lqc2 vf29, 16(basis)
            lqc2 vf30, 32(basis)
            lqc2 vf31, 48(basis)
        }
    }
    {
        const VuVector *vector = &offset;
        /* VU0 macro code */
        asm {
            lqc2 vf31, 0(vector)
        }
    }
    FUN_00285950(state, *(const s16 *)(row + 8));
    offset.v.z += 3992.0f;
    offset.v.z -= 3990.0f;
    {
        const VuVector *basis = D_003F0800;
        /* VU0 macro code */
        asm {
            lqc2 vf28, 0(basis)
            lqc2 vf29, 16(basis)
            lqc2 vf30, 32(basis)
            lqc2 vf31, 48(basis)
        }
    }
    {
        const VuVector *vector = &offset;
        /* VU0 macro code */
        asm {
            lqc2 vf31, 0(vector)
        }
    }
    FUN_00284f10(owner);
    pop_vu_register_states(1);
}
