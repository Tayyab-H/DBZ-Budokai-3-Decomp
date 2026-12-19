#include "m2c_prelude.h"
typedef struct Resource { u8 reserved[0xa4]; u8 *context; } Resource;
typedef struct Entry { u32 reserved; Resource *resource; u8 tail[0x1c]; } Entry;
typedef struct SceneState { u8 before[0x34]; Entry *entries; } SceneState;
typedef struct SceneDraw { u8 before[0x10]; u8 *record; u8 middle[0x1c]; s32 copy_enabled; u8 tail[0x2c]; } SceneDraw;
extern SceneState D_0051CCE0[];
extern s32 D_0051CD20[];
extern u8 D_00495718[];
extern u8 D_00495758[];
extern s32 D_00470238;
extern u8 *D_00470570;
extern void *memcpy_00125740(void *, const void *, u32);
extern void set_resource_translation_context(const void *,u32);
extern s32 FUN_001b0d10(void);
extern void FUN_001f5ab0(void *);
extern void FUN_001f3df0(void *);
extern void FUN_001f3d80(void *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void process_transform_matrix_descriptor(const void *);

void FUN_002ce3d0(SceneDraw *draw)
{
    union { u128 aligned; f32 lanes[4]; } selected;
    u8 *source = (u8 *)draw + 0x30;
    u8 *context;
    s32 index;
    SceneState *state;
    if (draw->copy_enabled != 0) {
        memcpy_00125740(D_00495718, source + 0x10, 0x10);
        memcpy_00125740(D_00495758, source + 0x20, 0x10);
    }
    FUN_001f5ab0(draw->record);
    state = D_0051CCE0;
    index = D_0051CD20[0];
    context = state->entries[index].resource->context;
    if (context != 0) {
        D_00470238 = 1;
        set_resource_translation_context(context, 0x02002000u);
    }
    if (FUN_001b0d10() == 1) {
        u128 *out = &selected.aligned;
        /* VU0 macro code */
asm volatile {
sqc2 vf0, 0(out)
}
    } else {
        const u128 *vector = *(const u128 **)(D_00470570 + 0x264);
        u128 *out = &selected.aligned;
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vector)
sqc2 vf1, 0(out)
}
        selected.lanes[1] = 0.0f;
    }
    FUN_001f3df0(draw);
    push_vu_register_state(0);
    {
        u128 *vector = &selected.aligned;
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vector)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddaz.xyzw acc, vf30, vf1z
vmaddw.xyzw vf31, vf31, vf0w
}
    }
    process_transform_matrix_descriptor(*(void **)(draw->record + 4));
    pop_vu_register_states(1);
    FUN_001f3d80(draw);
}
