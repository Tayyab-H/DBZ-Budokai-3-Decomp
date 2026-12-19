#include "m2c_prelude.h"
typedef struct Resource { u8 reserved[0xA4]; u8 *context; } Resource;
typedef struct Entry { u32 reserved; Resource *resource; u8 tail[0x1C]; } Entry;
typedef struct SceneState { u8 before[0x34]; Entry *entries; } SceneState;
typedef struct RenderRecord {
    u8 before[4];
    u8 **matrix;
    u8 between[8];
    u8 *effect;
} RenderRecord;

typedef struct SceneDraw {
    u8 before[0x10];
    RenderRecord *record;
    u8 middle[0x1C];
    s32 copy_enabled;
    u8 inline_data[0x7C];
} SceneDraw;

typedef char SceneDraw_size[(sizeof(SceneDraw) == 0xB0) ? 1 : -1];
typedef union { u128 quad; f32 lanes[4]; } Selected;
extern SceneState D_0051CCE0[];
extern s32 D_0051CD20[];
extern const u128 D_00456740[];
extern u8 D_00495718[];
extern u8 D_00495758[];
extern s32 D_00470238;
extern u8 *D_00470570;
extern void *memcpy_00125740(void *, const void *, u32);
extern void set_resource_translation_context(u8 *, s32);
extern void FUN_001f5ab0(void *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void process_transform_matrix_descriptor(u8 **);
void FUN_002ce0a0(u8 *record)
{
    u128 positions[47];
    Selected selected;
    SceneDraw *draw = (SceneDraw *)record;
    u8 *source = (u8 *)draw + 0x30;
    SceneState *state;
    s32 slot;
    u8 *context;
    const u128 *from;
    u128 *to;
    s32 count;
    s32 remain, i;
    if (draw->copy_enabled != 0) {
        memcpy_00125740(D_00495718, source + 0x10, 0x10);
        memcpy_00125740(D_00495758, source + 0x20, 0x10);
    }
    FUN_001f5ab0(draw->record);
    state = D_0051CCE0;
    slot = D_0051CD20[0];
    context = state->entries[slot].resource->context;
    if (context != 0) {
        D_00470238 = 1;
        set_resource_translation_context(context, 0x02002000);
    }
    from = D_00456740;
    to = positions;
    remain = 47;
    do {
        *to++ = *from++;
    } while (--remain > 0);
    count = 47;
    {
        u128 *out = &selected.quad;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(out)
        }
    }
    {
        const u128 *current = *(const u128 **)(D_00470570 + 0x264);
        u128 *out = &selected.quad;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(current)
            sqc2 vf1, 0(out)
        }
    }
    selected.lanes[0] = 450.0f * (f32)(s32)(selected.lanes[0] / 450.0f);
    selected.lanes[2] = 450.0f * (f32)(s32)(selected.lanes[2] / 450.0f);
    selected.lanes[1] = 0.0f;
    push_vu_register_state(0);
    {
        u128 *vector = &selected.quad;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(vector)
            vmulax.xyzw acc, vf28, vf1x
            vmadday.xyzw acc, vf29, vf1y
            vmaddaz.xyzw acc, vf30, vf1z
            vmaddw.xyzw vf31, vf31, vf0w
        }
    }
    for (i = 0; i < count; ++i) {
        u128 *vector;
        push_vu_register_state(0);
        vector = &positions[i];
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(vector)
            vmulax.xyzw acc, vf28, vf1x
            vmadday.xyzw acc, vf29, vf1y
            vmaddaz.xyzw acc, vf30, vf1z
            vmaddw.xyzw vf31, vf31, vf0w
        }
        process_transform_matrix_descriptor(draw->record->matrix);
        pop_vu_register_states(1);
    }
    pop_vu_register_states(1);
}
