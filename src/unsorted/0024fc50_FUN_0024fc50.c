#include "m2c_prelude.h"
#include "descriptor_render_state.h"
#include "vu_matrix_state.h"

typedef union EffectVec {
    u128 alignment;
    f32 lanes[4];
} EffectVec;
typedef struct EffectDrawParams {
    u8 reserved00[0x20];
    s16 resource_bank;
    s16 resource_id;
    u8 reserved24[0x36];
    s16 optional_bank;
    u8 reserved5C[4];
    s16 optional_id;
} EffectDrawParams;

extern u8 *FUN_0020b020(s32, s32, s32);
extern s32 FUN_0020ad30(s32, s32, s32);
extern u8 *FUN_0020ae80(s32, s32, s64);
extern void set_resource_translation_context(u8 *, s32);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern void FUN_00209c50(void);

extern u8 *volatile D_00470570;
extern u8 *D_0046FE54;
extern void FUN_00209d70(const void *);
typedef struct EffectRecord EffectRecord;
extern void FUN_00209b50(EffectRecord *, const u128 *, s32);

typedef struct EffectDrawRecord {
    u8 reserved00[8];
    u8 *actor;
    EffectDrawParams *params;
    u8 reserved10[0x10];
    EffectVec position;
    u8 reserved30[0x14];
    u8 *first;
    u8 *second;
} EffectDrawRecord;

void FUN_0024fc50(EffectDrawRecord *effect)
{
    EffectVec delta;
    EffectDrawParams *params;
    u8 *actor;
    s32 mode;
    u8 *header;
    s32 offset;
    s16 selector;
    const u8 *matrix;
    u8 *effect_globals;
    actor = effect->actor;
    params = effect->params;
    mode = *(s32 *)(actor + 0x1350);
    header = FUN_0020b020(mode, params->resource_bank, params->resource_id);
    offset = FUN_0020ad30(mode, params->resource_bank, params->resource_id);
    set_resource_translation_context(header, offset);
    selector = params->optional_id;
    if (selector) {
        u8 *context = FUN_0020ae80(mode, params->optional_bank, (s64)selector);
        if (context)
            set_descriptor_context_pointer(context);
    }

    push_vu_register_state(0);
    matrix = D_00470570 + 0x60;
    /* Original VU0 load of the scene matrix. */
    asm volatile {
        lqc2 vf28, 0(matrix)
        lqc2 vf29, 0x10(matrix)
        lqc2 vf30, 0x20(matrix)
        lqc2 vf31, 0x30(matrix)
    }
    {
        EffectVec *out = &delta;
        const EffectVec *position = &effect->position;
        const EffectVec *scene_position = *(const EffectVec **)(D_00470570 + 0x264);
        /* Original VU0 offset from effect position to scene position. */
        asm volatile {
            lqc2 vf1, 0(scene_position)
            lqc2 vf2, 0(position)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
    }
    FUN_00209d70(delta.lanes);

    if (effect->first) {
        copy_vu_matrix_stack_top_or_load(0);
        {
            const EffectVec *position = &effect->position;
            /* Original VU0 translation of the active scene matrix. */
            asm volatile {
                lqc2 vf1, 0(position)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddaz.xyzw acc, vf30, vf1z
                vmaddw.xyzw vf31, vf31, vf0w
            }
        }
        dispatch_descriptor_record_phase_callbacks(effect->first);
    }
    if (effect->second) {
        copy_vu_matrix_stack_top_or_load(0);
        FUN_00209b50((EffectRecord *)effect->second, &effect->position.alignment, 0);
        dispatch_descriptor_record_phase_callbacks(effect->second);
    }
    pop_vu_register_states(1);
    FUN_00209c50();

    effect_globals = D_0046FE54;
    if (*(u8 **)(effect_globals + 0x5C) != 0 &&
        (s32)*(s16 *)(effect_globals + 0x62) == *(s32 *)(actor + 0x1350)) {
        header = FUN_0020b020(0, 7, 0);
        offset = FUN_0020ad30(mode, 7, 0);
        set_resource_translation_context(header, offset);
        push_vu_register_state(0);
        matrix = D_00470570 + 0x60;
        /* Original VU0 load of the scene matrix. */
        asm volatile {
            lqc2 vf28, 0(matrix)
            lqc2 vf29, 0x10(matrix)
            lqc2 vf30, 0x20(matrix)
            lqc2 vf31, 0x30(matrix)
        }
        {
            EffectVec *out = &delta;
            const EffectVec *position = &effect->position;
            const EffectVec *scene_position = *(const EffectVec **)(D_00470570 + 0x264);
            /* Original VU0 offset from effect position to scene position. */
            asm volatile {
                lqc2 vf1, 0(scene_position)
                lqc2 vf2, 0(position)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        }
        FUN_00209d70(delta.lanes);
        copy_vu_matrix_stack_top_or_load(0);
        {
            const EffectVec *position = &effect->position;
            /* Original VU0 translation of the active scene matrix. */
            asm volatile {
                lqc2 vf1, 0(position)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddaz.xyzw acc, vf30, vf1z
                vmaddw.xyzw vf31, vf31, vf0w
            }
        }
        dispatch_descriptor_record_phase_callbacks(*(u8 **)(D_0046FE54 + 0x5C));
        pop_vu_register_states(1);
        FUN_00209c50();
    }
}
