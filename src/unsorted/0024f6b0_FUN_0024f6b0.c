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
extern void *FUN_0020ae80(s32, s32, s64);
extern void set_resource_translation_context(u8 *, s32);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern void FUN_00209c50(void);

extern u8 *volatile D_00470570;
extern void FUN_00209d70(const f32 *);
typedef struct EffectRecord EffectRecord;
extern void FUN_00209b50(EffectRecord *, const u128 *, s32);

typedef struct EffectDrawRecord {
    u8 reserved00[8];
    u8 *actor;
    EffectDrawParams *params;
    u8 reserved10[0x10];
    EffectVec position;
    u8 reserved30[0x14];
    u8 *record;
} EffectDrawRecord;

void FUN_0024f6b0(EffectDrawRecord *effect)
{
    EffectVec delta;
    EffectDrawParams *params = effect->params;
    s32 mode = *(s32 *)(effect->actor + 0x1350);
    u8 *header = FUN_0020b020(mode, params->resource_bank, params->resource_id);
    s32 offset = FUN_0020ad30(mode, params->resource_bank, params->resource_id);
    s16 selector;
    set_resource_translation_context(header, offset);
    selector = params->optional_id;
    if (selector) {
        void *context = FUN_0020ae80(mode, params->optional_bank, (s64)selector);
        if (context)
            set_descriptor_context_pointer(context);
    }
    if (effect->record) {
        const u8 *matrix;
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
        FUN_00209b50((EffectRecord *)effect->record, &effect->position.alignment, 0);
        dispatch_descriptor_record_phase_callbacks(effect->record);
        pop_vu_register_states(1);
        FUN_00209c50();
    }
}
