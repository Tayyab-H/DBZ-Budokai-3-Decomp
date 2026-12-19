#include "m2c_prelude.h"
#include "vu_matrix_rotation.h"

typedef struct MoviePresentation MoviePresentation;

typedef struct {
    void *node;
    u32 phase;
    s16 mode;
    u8 tail[2];
} MovieRow;

typedef struct {
    u8 space[0x30];
    MovieRow rows[13];
    u8 reservedcc[0x2c];
    u32 phase;
} MovieRowOwner;

typedef char MovieRowsABI[sizeof(MovieRow) == 0xc ? 1 : -1];

typedef union {
    u128 alignment;
    struct { f32 x, y, z, w; } v;
} VuVector;

extern const VuVector D_003F0800[4];
extern const VuVector D_00456E10[1];
extern s32 push_vu_register_state(const void *context);
extern s32 pop_vu_register_states(u32 count);
extern void compose_vu_translation_from_three_axes(f32 x, f32 y, f32 z);
extern void FUN_0013b500(s32 flags);
extern void FUN_002e46a0(MoviePresentation *state, s16 mode);
extern void FUN_002e4ac0(MoviePresentation *state, s16 mode);

void FUN_002e4bf0(void *raw, s16 index)
{
    struct { VuVector defaults; VuVector offset; } frame;
    MovieRowOwner *owner = (MovieRowOwner *)raw;
    MovieRow *row = &owner->rows[index];

    frame.defaults = D_00456E10[0];
    push_vu_register_state(D_003F0800);
    compose_vu_translation_from_three_axes(0.0f, 460.0f, -4000.0f);
    FUN_0013b500(0x1600);
    {
        u32 row_phase = row->phase;
        u32 origin_phase = owner->phase;
        rotate_loaded_vu_matrix_pair_about_y(row_phase - origin_phase);
    }
    compose_vu_translation_from_three_axes(0.0f, 0.0f, 1360.0f);
    {
        VuVector *vector = &frame.offset;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf31, 0(vector)
        }
    }

    frame.offset.v.z += 4000.0f;
    frame.offset.v.z *= 2.0f;
    frame.offset.v.z -= 4000.0f;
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
        const VuVector *vector = &frame.offset;
        /* VU0 macro code */
        asm {
            lqc2 vf31, 0(vector)
        }
    }
    FUN_002e46a0((MoviePresentation *)owner, row->mode);
    frame.offset.v.z += 1.0f;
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
        const VuVector *vector = &frame.offset;
        /* VU0 macro code */
        asm {
            lqc2 vf31, 0(vector)
        }
    }
    FUN_002e4ac0((MoviePresentation *)owner, row->mode);
    pop_vu_register_states(1);
}
