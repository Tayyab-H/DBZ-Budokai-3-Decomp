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

extern void FUN_00209d20(const void *);
extern void FUN_00209950(u8 *, u8 *, s32);

typedef struct EffectDrawRecord {
    u8 reserved00[8];
    u8 *actor;
    EffectDrawParams *params;
    u8 reserved10[0x30];
    EffectVec orientation;
    u32 reserved50;
    u8 *record;
} EffectDrawRecord;

void FUN_0024f150(EffectDrawRecord *effect)
{
    u8 *actor = effect->actor;
    EffectDrawParams *params = effect->params;
    s32 mode = *(s32 *)(actor + 0x1350);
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
        FUN_00209d20(0);
        if (*(s32 *)(actor + 0x1CFC) == 0x1B ||
            *(s32 *)(actor + 0xB9C) == 0x20)
            FUN_00209950(effect->record, (u8 *)&effect->orientation, 0);
        dispatch_descriptor_record_phase_callbacks(effect->record);
        FUN_00209c50();
    }
}
