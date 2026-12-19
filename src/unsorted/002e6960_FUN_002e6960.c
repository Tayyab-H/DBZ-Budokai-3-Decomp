#include "m2c_prelude.h"

typedef struct {
    u8 unk00[0x28];
    u8 *record;
    f32 opacity;
    u8 unk30[0x9D];
    s8 selector;
    u8 unkCE[2];
    s16 view_mode;
    u8 unkD2[0x1E];
    u16 param;
    u8 unkF2[2];
    u8 enabled;
    u8 unkF5[3];
    s32 unkF8, unkFC, unk100;
    u8 unk104[0x10];
    u8 *child;
} MenuState;

extern u8 *D_00470948;
extern u16 D_004B4B50[];
extern s8 D_004B4B59[], D_004B4B63[];
extern u8 D_005C4120[];
extern const char D_0046F540[], D_0046F550[], D_0046F568[];

extern void FUN_002e6590(u8 *);
extern void FUN_002e5600(void *);
extern u8 *register_tcb(u32, u32, u32, u32, u32, const char *);
extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset_001258f8(void *, s32, u32);
extern void FUN_002e4030(void *);
extern void append_render_queue_record(u8 *);
extern void FUN_002e53b0(void *, u16);
extern s32 FUN_002c0630(s32, s32, s32);

void FUN_002e6960(u8 selector)
{
    u8 *context;
    MenuState *state;
    u16 file_mask;
    context = D_00470948;
    file_mask = *D_004B4B50;

    context = (*(u8 **)(context + 8) = register_tcb((u32)FUN_002e6590, 0, 0x2600, 8, 2, D_0046F540));
    state = (*(MenuState **)(context + 0x30) = (MenuState *)allocate_pool_block(0x118, 0, D_0046F550, 0x11E));
    memset_001258f8(state, 0, 0x118);

    state->view_mode = 0;
    switch (*D_005C4120) {
    case 0: state->view_mode = 2; break;
    case 1: state->view_mode = 0x86; break;
    case 2: state->view_mode = 0x86; break;
    default: break;
    }
    state->param = selector;
    state->unkF8 = 0;
    state->unkFC = 0;
    state->unk100 = 0;
    state->enabled = 1;
    state->opacity = 1.0f;
    state->child = register_tcb((u32)FUN_002e5600, 0, 0x2680, 8, 2, D_0046F568);
    {
        u8 *child = state->child;
        *(s16 *)(child + 0x34) = -1;
        *(s16 *)(child + 0x36) = -1;
    }
    FUN_002e4030(state);
    *(f32 *)(state->record + 0x5C) = state->opacity;
    append_render_queue_record(state->record);

    switch (*D_004B4B59) {
    case 1:
    case 2:
        state->selector = *D_004B4B63 != 0 ? 2 : 1;
        break;
    case 0:
    case 3:
        state->selector = 3;
        break;
    default: break;
    }
    FUN_002e53b0(state, (u16)(file_mask | 0x1000u));
    *(s32 *)((u8 *)state + 8) = FUN_002c0630(0x107FC, 0x4000, 0);
}
