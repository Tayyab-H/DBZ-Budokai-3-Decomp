#include "m2c_prelude.h"

typedef struct {
    u8 reserved00[0x30];
    s32 slot;
} SofdecRenderControl;

typedef struct MoviePresentation {
    u8 reserved00[4];
    u8 *resource_context;
    u8 reserved08[0xc6];
    u8 frame_delay;
    u8 reservedcf[0x25];
    u8 presentation_mode;
    u8 reservedf5[0x1f];
    SofdecRenderControl *movie;
} MoviePresentation;

typedef union {
    u128 alignment;
    struct { f32 x, y, z, w; } v;
} VuVector;

extern const VuVector D_003F0800[4];
extern s32 query_sofdec_playback_state(s32 slot);
extern s32 build_sofdec_frame_transfer_packet(s32 slot);
extern void push_vu_register_state(const void *context);
extern void pop_vu_register_states(u32 count);
extern void compose_vu_translation_from_three_axes(f32 x, f32 y, f32 z);
extern void FUN_0013b500(s32 flags);
extern void FUN_002e40d0(MoviePresentation *state);
extern void FUN_002e4ac0(MoviePresentation *state, s16 mode);

void FUN_002e44a0(MoviePresentation *state)
{
    VuVector offset;
    s32 slot;
    s32 playback;
    s32 transfer;
    s32 delay;

    if (state->presentation_mode != 2)
        return;
    slot = state->movie->slot;
    if (slot < 0)
        return;

    playback = 4;
    if (slot >= 0)
        playback = query_sofdec_playback_state(slot);
    if (playback != 2)
        return;

    transfer = build_sofdec_frame_transfer_packet(slot);
    switch (transfer) {
    case 1:
        delay = state->frame_delay;
        if (delay < 2) {
            state->frame_delay = delay + 1;
            return;
        }
        break;
    case 2:
        delay = state->frame_delay;
        if (delay <= 0)
            return;
        if (delay == 1) {
            state->frame_delay = 2;
            return;
        }
        break;
    default:
        return;
    }

    delay = state->frame_delay;
    if (delay < 5) {
        state->frame_delay = delay + 1;
        return;
    }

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
        VuVector *vector = &offset;
        /* VU0 macro code */
        asm {
            lqc2 vf31, 0(vector)
        }
    }
    FUN_002e40d0(state);
    offset.v.z += 1.0f;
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
        VuVector *vector = &offset;
        /* VU0 macro code */
        asm {
            lqc2 vf31, 0(vector)
        }
    }
    FUN_002e4ac0(state, 0);
    pop_vu_register_states(1);
}
