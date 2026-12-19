#include "m2c_prelude.h"
#include "scene_transition_state.h"
#include "scene_runtime_quad_draw.h"

extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern s32 FUN_00143f20(s32, s32, f32);
extern void FUN_002d2ad0(f32, f32[4], f32[4]);
extern void reconfigure_scene_video_display_mode(s32);
extern void render_scene_transition_overlay(const void *, s32, const f32 *, const f32 *);
extern void set_gs_overlay_level(f32);
extern void finish_scene_transition_overlay_alternate_phase(void *);
extern s8 D_004703F4;
extern f32 D_0047042C, D_00470430;
extern u16 D_00492FCC[], D_00492FCE[], D_00492FD2[];
extern u16 D_00493084[], D_00493086[], D_0049308A[];
extern f32 D_004E0614[];

#define PLAY_CUE(cue) do { \
    FUN_00143f20(0, 0, D_004E0614[0]); \
    if (!(D_004E0614[0] <= 0.0f)) \
        FUN_00143d60(0, 0, (cue), 0); \
} while (0)

void update_scene_transition_overlay_timer_and_controls(void *task_context)
{
    SceneTransitionTaskCallbackSlot *task = task_context;
    volatile SceneTransitionOverlayState *state = g_scene_transition_overlay_state;
    s32 primary = D_00492FCE[0] | D_00493086[0];
    f32 increment;
    f32 transition[4], resource[4], position[4], offset[4], size[4];
    volatile SceneTransitionOverlayState *overlay;
    SceneTransitionTaskCallback callback;
    s8 level;

    if (D_004703F4 != 3)
        increment = 1.0f;
    else
        increment = 1.2f;
    state->elapsed_time += increment;
    transition[0] = 0.0f;
    transition[1] = 40.0f;
    transition[2] = 1.0f;
    transition[3] = 1.0f;
    resource[0] = 540.0f;
    resource[1] = 128.0f;
    resource[2] = 1.0f;
    resource[3] = 1.0f;
    overlay = g_scene_transition_overlay_state;
    FUN_002d2ad0(overlay->transition_progress, transition, resource);

    {
        f32 half = 2.0f;
        f32 height = D_00470430 / half;
        f32 width = D_0047042C / half;
        f32 y = height - 30.0f;
        position[0] = width;
        position[1] = y;
        position[2] = 80.0f;
        position[3] = 1.0f;
        emit_scene_runtime_resource_quad(g_scene_transition_overlay_state->resource_header, 4, 0x80000, position);
    }

    offset[1] = 256.0f;
    offset[0] = 0.0f;
    size[0] = 80.0f;
    offset[2] = 1.0f;
    size[1] = 44.0f;
    offset[3] = 1.0f;
    size[2] = 1.0f;
    size[3] = 1.0f;
    overlay = g_scene_transition_overlay_state;
    {
        s32 selection = overlay->vertical_selection;
        render_scene_transition_overlay(overlay->resource_header, selection, offset, size);
    }
    if (!(state->elapsed_time < 600.0f)) {
        state->elapsed_time = 0.0f;
        state->vertical_selection = 1;
        reconfigure_scene_video_display_mode(0);
        set_gs_overlay_level(1.0f);
        callback = finish_scene_transition_overlay_alternate_phase;
        task->callback = callback == 0 ? 0 : callback;
        return;
    }
    if (primary & 0x1000) {
        PLAY_CUE(5);
        state->elapsed_time = 0.0f;
        state->vertical_selection = 1;
        reconfigure_scene_video_display_mode(0);
        set_gs_overlay_level(1.0f);
        callback = finish_scene_transition_overlay_alternate_phase;
        task->callback = callback == 0 ? 0 : callback;
        return;
    }
    if (primary & 0x4000) {
        PLAY_CUE(3);
        state->elapsed_time = 0.0f;
        if (state->vertical_selection) {
            reconfigure_scene_video_display_mode(0);
            set_gs_overlay_level(1.0f);
        }
        callback = finish_scene_transition_overlay_alternate_phase;
        task->callback = callback == 0 ? 0 : callback;
        return;
    }
    if (primary & 0x50) {
        PLAY_CUE(2);
        state->vertical_selection++;
        state->vertical_selection &= 1;
    }
    if ((D_00492FCC[0] | D_00493084[0]) & 0x400) {
        switch ((D_00492FD2[0] | D_0049308A[0]) & 0xA00) {
        case 0x800:
            level = state->overlay_level;
            if (level != 100) {
                state->overlay_level = level + 5;
                if (state->overlay_level > 100)
                    state->overlay_level = 100;
                set_gs_overlay_level(0.01f * (f32)state->overlay_level);
                state->elapsed_time = 0.0f;
            }
            break;
        case 0x200:
            level = state->overlay_level;
            if (level != 0) {
                state->overlay_level = level - 5;
                if (state->overlay_level < 0)
                    state->overlay_level = 0;
                set_gs_overlay_level(0.01f * (f32)state->overlay_level);
                state->elapsed_time = 0.0f;
            }
            break;
        }
    }
}
