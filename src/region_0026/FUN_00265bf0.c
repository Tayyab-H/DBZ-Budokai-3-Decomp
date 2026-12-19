#include "m2c_prelude.h"

#include "selection_menu_task.h"

s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
void FUN_001f07b0(s8);
void FUN_002b5fd0(u64, s32);
void FUN_002c0490(void *, s64);
void FUN_002e3f60(s32, s32, s32);
void FUN_002e3f80(unsigned long, s32);
void cleanup_audio_routes(s32);
s32 get_audio_route_state(s32);
s32 request_audio_resource_on_route(s32, u32, s32);
extern void FUN_00265b40(u8 *);
extern u16 D_00492FCE[], D_00492FD2[], D_00493032[];
extern u16 D_00493086[], D_0049308A[], D_004930EA[];
extern f32 D_004E0614[];

void FUN_00265bf0(void *arg)
{
    SelectionMenuTask *task = arg;
    SelectionMenuState *state = task->selection;
    SelectionCallback callback;

    if ((D_00492FCE[0] | D_00493086[0]) & 1)
        FUN_002b5fd0(0x0080004000040000ULL, 3);
    FUN_00265800(state);
    if ((D_00492FCE[0] | D_00493086[0]) & 0x4000) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 3, 0);
        switch (state->selected) {
        case 0:
            FUN_002e3f80(0, 1);
            FUN_002e3f60(0, -1, 0);
            callback.selection_menu = FUN_00265a00;
            task->callback.selection_menu = callback.selection_menu == 0 ? 0 : callback.selection_menu;
            break;
        case 1:
            FUN_002e3f80(0, 1);
            FUN_002e3f60(1, -1, 0);
            callback.selection_menu = FUN_00265a00;
            task->callback.selection_menu = callback.selection_menu == 0 ? 0 : callback.selection_menu;
            break;
        default:
            cleanup_audio_routes(state->audio_route);
            FUN_001f07b0(5);
            break;
        }
    } else if (((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 2, 0);
        if (((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x10) {
            if (state->selected != 0)
                state->selected = state->selected - 1;
            else
                state->selected = state->count - 1;
        } else if (state->selected >= state->count - 1) {
            state->selected = 0;
        } else {
            state->selected = state->selected + 1;
        }
        FUN_002c0490(state->cue_node, (s16)(state->selected + 1));
        {
            u32 cues[3] = {0x10EA, 0x10EB, 0x10EC};
            state->audio_route = request_audio_resource_on_route(1, cues[state->selected] | 0x20000, 0);
        }
        state->playback_phase = (state->selected + 1) * 2;
    } else {
        if ((state->playback_phase == 1) && (get_audio_route_state(state->audio_route) == 5)) {
            FUN_002c0490(state->cue_node, (s16)(state->selected + 1));
            {
                u32 cues[3] = {0x10EA, 0x10EB, 0x10EC};
                state->audio_route = request_audio_resource_on_route(1, cues[state->selected] | 0x20000, 0);
            }
            state->playback_phase = (state->selected + 1) * 2;
        } else if (!(state->playback_phase & 1) && (get_audio_route_state(state->audio_route) == 5)) {
            u32 cues[4] = {0x10ED, 0x10EE, 0x10EF, 0x10F0};
            state->audio_route = request_audio_resource_on_route(1, cues[(s32)state->playback_phase >> 1] | 0x20000, 0);
            state->playback_phase = state->playback_phase + 1;
        }
        if ((D_00492FCE[0] | D_00493086[0]) & 0x1000) {
            FUN_00143f20(0, 0, D_004E0614[0]);
            if (!(D_004E0614[0] <= 0.0f))
                FUN_00143d60(0, 0, 5, 0);
            cleanup_audio_routes(state->audio_route);
            callback.fade_out = FUN_00265b40;
            task->callback.fade_out = callback.fade_out == 0 ? 0 : callback.fade_out;
            return;
        }
    }
}
