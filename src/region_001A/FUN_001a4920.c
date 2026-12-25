#include "m2c_prelude.h"

typedef struct DepthRenderResource {
    s32 flags;
} DepthRenderResource;
typedef struct DepthRenderAuxiliary {
    u8 template_bytes[16];
    f32 parameter_x;
    f32 parameter_y;
} DepthRenderAuxiliary;
typedef union DepthRenderHookState {
    struct {
        f32 parameter_x;
        f32 parameter_y;
    } direct;
    DepthRenderAuxiliary *indirect;
} DepthRenderHookState;
typedef struct DepthRenderRecord {
    u8 pad00[0xC];
    const DepthRenderResource *resource;
    u8 pad10[0x250];
    DepthRenderHookState hook_state;
} DepthRenderRecord;

extern void *memcpy_00125740(void *, const void *, u32);
extern f32 D_00495718[];
extern f32 D_00495758[];
extern u8 D_004958A0[][16];

void FUN_001a4920(DepthRenderRecord *record)
{
    const DepthRenderResource *resource = record->resource;
    DepthRenderHookState *state = &record->hook_state;
    s32 mode;

    if (resource == 0)
        return;
    mode = (resource->flags & 0x03C00000) >> 22;
    if (mode == 0)
        return;

    switch (mode) {
    case 6:
        D_00495718[0] = state->direct.parameter_x;
        D_00495758[0] = state->direct.parameter_y;
        break;
    case 7:
        D_00495718[1] = state->direct.parameter_x;
        D_00495758[1] = state->direct.parameter_y;
        break;
    case 8:
        D_00495718[2] = state->direct.parameter_x;
        D_00495758[2] = state->direct.parameter_y;
        break;
    case 9:
        D_00495718[3] = state->direct.parameter_x;
        D_00495758[3] = state->direct.parameter_y;
        break;
    case 10:
        memcpy_00125740(D_004958A0[0], record->hook_state.indirect, 0x10);
        D_00495718[4] = record->hook_state.indirect->parameter_x;
        D_00495758[4] = record->hook_state.indirect->parameter_y;
        break;
    case 11:
        memcpy_00125740(D_004958A0[1], record->hook_state.indirect, 0x10);
        D_00495718[5] = record->hook_state.indirect->parameter_x;
        D_00495758[5] = record->hook_state.indirect->parameter_y;
        break;
    case 12:
        memcpy_00125740(D_004958A0[2], record->hook_state.indirect, 0x10);
        D_00495718[6] = record->hook_state.indirect->parameter_x;
        D_00495758[6] = record->hook_state.indirect->parameter_y;
        break;
    case 13:
        memcpy_00125740(D_004958A0[3], record->hook_state.indirect, 0x10);
        D_00495718[7] = record->hook_state.indirect->parameter_x;
        D_00495758[7] = record->hook_state.indirect->parameter_y;
        break;
    }
}
