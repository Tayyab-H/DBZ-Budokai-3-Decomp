#include "m2c_prelude.h"
#include "vu_matrix_state.h"

typedef struct { u8 prefix[0x40]; f32 transform[4][4]; u8 tail[0x2140 - 0x80]; } EffectSlot;
extern EffectSlot D_00568C90[];
extern void FUN_0020d5c0(void *output, const void *source, const void *position, s32 mode);

void FUN_0020e210(s32 slot, s32 kind)
{
    f32 position[4] __attribute__((aligned(16)));
    EffectSlot *entry = &D_00568C90[slot];
    f32 *saved;
    save_vu_matrix_and_load_optional(entry->transform);
    saved = position;
    /* VU0 macro code */
    asm volatile {
        sqc2 vf31, 0(saved)
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
    FUN_0020d5c0(entry->transform, 0, position, kind);
}
