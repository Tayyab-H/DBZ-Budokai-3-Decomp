#include "m2c_prelude.h"
#include "vu_matrix_state.h"
#include <stddef.h>

typedef struct EffectSlot {
    u8 prefix[0x40];
    f32 matrix[4][4];
    u8 reserved_080[8];
    u8 *resource;
    u8 reserved_08C[8];
    void *descriptor;
    u8 reserved_098[0x204C];
    s32 resource_slot;
    u8 *phases;
    u32 flags;
    u8 reserved_20F0[0x50];
} EffectSlot;

typedef char EffectLayout[(sizeof(EffectSlot) == 0x2140 &&
    offsetof(EffectSlot, phases) == 0x20E8 &&
    offsetof(EffectSlot, matrix) == 0x40) ? 1 : -1];

extern EffectSlot D_00568C90[];
extern u8 *D_00470570;
extern s32 D_00470238;
extern void set_descriptor_context_pointer(void *descriptor);
extern void set_resource_translation_context(u8 *resource, s32 slot);
extern void dispatch_descriptor_record_phase_callbacks(u8 *phases);
extern void transform_vectors_with_vu_matrix(const f32 matrix[4][4]);
extern void FUN_0020d5c0(void *output, const void *source, const void *position, s32 mode);
extern void FUN_00209d20(const void *matrix);
extern void FUN_00209c50(void);

void FUN_0020ec70(s32 slot)
{
    EffectSlot *entry;

    if (*(s8 *)(D_00470570 + 0x8975) == 1)
        return;
    entry = (EffectSlot *)((u32)D_00568C90 + (u32)slot * 0x2140u);
    if (entry->phases == 0)
        return;
    if (entry->descriptor != 0)
        set_descriptor_context_pointer(entry->descriptor);
    if (entry->resource != 0) {
        D_00470238 = 0;
        set_resource_translation_context(entry->resource, entry->resource_slot);
    }
    if (entry->flags & 0x80) {
        f32 pos[4] __attribute__((aligned(16)));
        f32 *save;
        save_vu_matrix_and_load_optional(entry->matrix);
        save = pos;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf31, 0(save)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        FUN_0020d5c0(entry->matrix, 0, pos, 7);
    }
    push_vu_register_state(D_00470570 + 0x60);
    transform_vectors_with_vu_matrix(entry->matrix);
    FUN_00209d20(0);
    {
        f32 *matrix = &entry->matrix[0][0];
        /* VU0 macro code */
        asm volatile {
            lqc2 vf28, 0(matrix)
            lqc2 vf29, 0x10(matrix)
            lqc2 vf30, 0x20(matrix)
            lqc2 vf31, 0x30(matrix)
        }
    }
    dispatch_descriptor_record_phase_callbacks(entry->phases);
    pop_vu_register_states(1);
    FUN_00209c50();
}
