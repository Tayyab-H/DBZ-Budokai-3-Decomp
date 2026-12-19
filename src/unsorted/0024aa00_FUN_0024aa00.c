#include "m2c_prelude.h"
#include "descriptor_render_state.h"
#include "motion_object.h"
#include "vu_matrix_state.h"

typedef union EffectVec {
    u128 align;
    MotionVector4 translation;
    f32 lane[4];
} EffectVec;

typedef struct EffectDrawParams {
    u8 reserved00[0x20];
    s16 main_bank, main_id;
    u8 reserved24[0xE];
    s16 bank_second;
    u8 reserved34[4];
    s16 id_second;
    u8 reserved3A[0x20];
    s16 bank_first;
    u8 reserved5C[4];
    s16 id_first;
    u8 reserved62[4];
    s16 bank_third;
    u8 reserved68[4];
    s16 id_third;
    u8 reserved6E[0x22];
    s16 bank_fourth;
    u8 reserved92[6];
    s16 id_fourth;
} EffectDrawParams;

typedef struct DrawRecord {
    u8 reserved00[8];
    u8 *actor;
    EffectDrawParams *params;
    u8 reserved10[0x10];
    EffectVec position;
    u8 reserved30[0x10];
    MotionQuaternion rotation;
    u32 reserved50;
    u8 *render_record;
    u32 reserved58;
    f32 selection;
} DrawRecord;

extern u8 *FUN_0020b020(s32, s32, s32);
extern s32 FUN_0020ad30(s32, s32, s32);
extern u8 *FUN_0020ae80(s32, s32, s64);
extern void set_resource_translation_context(u8 *, s32);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern void FUN_00209c50(void);
extern void FUN_00209d70(const void *);
extern u8 *volatile D_00470570;

void FUN_0024aa00(DrawRecord *effect)
{
    u8 *actor = effect->actor;
    EffectDrawParams *params = effect->params;
    s32 mode = *(s32 *)(actor + 0x1350);
    u8 *header = FUN_0020b020(mode, params->main_bank, params->main_id);
    s32 offset = FUN_0020ad30(mode, params->main_bank, params->main_id);
    u8 *context;
    EffectVec delta;
    const u8 *matrix;
    f32 choice;
    set_resource_translation_context(header, offset);
    if (*(s32 *)(actor + 0xB9C) == 0x10) {
        choice = effect->selection;
        if (choice < 0.5f) {
            context = FUN_0020ae80(mode, params->bank_first, params->id_first);
        } else if (!(choice < 0.5f) && choice < 0.75f) {
            context = FUN_0020ae80(mode, params->bank_second, params->id_second);
        } else {
            choice = effect->selection;
            if (!(choice < 0.75f) && choice < 0.9f)
                context = FUN_0020ae80(mode, params->bank_third, params->id_third);
            else
                context = FUN_0020ae80(mode, params->bank_fourth, params->id_fourth);
        }
    } else {
        choice = effect->selection;
        if (choice < 0.25f) {
            context = FUN_0020ae80(mode, params->bank_first, params->id_first);
        } else if (!(choice < 0.25f) && choice < 0.5f) {
            context = FUN_0020ae80(mode, params->bank_second, params->id_second);
        } else {
            choice = effect->selection;
            if (!(choice < 0.5f) && choice < 0.75f)
                context = FUN_0020ae80(mode, params->bank_third, params->id_third);
            else
                context = FUN_0020ae80(mode, params->bank_fourth, params->id_fourth);
        }
    }
    if (context)
        set_descriptor_context_pointer(context);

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
        /* Original VU0 offset from the effect to the scene. */
        asm volatile {
            lqc2 vf1, 0(scene_position)
            lqc2 vf2, 0(position)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
    }
    FUN_00209d70(&delta);
    if (effect->render_record) {
        copy_vu_matrix_stack_top_or_load(0);
        {
            EffectVec *to = &delta;
            const EffectVec *from = &effect->position;
            /* Original VU0 copy of the effect position for the draw. */
            asm volatile {
                lqc2 vf1, 0(from)
                sqc2 vf1, 0(to)
            }
        }
        {
            f32 old_y = delta.translation.y;
            f32 y_offset = 4.5f;
            delta.translation.y = old_y - y_offset;
        }
        apply_quaternion_transform_to_vu_matrix(&effect->rotation, &delta.translation);
        dispatch_descriptor_record_phase_callbacks(effect->render_record);
    }
    pop_vu_register_states(1);
    FUN_00209c50();
}
