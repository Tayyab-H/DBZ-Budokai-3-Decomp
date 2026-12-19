#include "m2c_prelude.h"
#include "scene_transition_state.h"
#include "scene_runtime_quad_draw.h"
#include "scene_transition_overlay.h"
/* Native slot: snapshot the original owner for the update; reload for each draw. */
extern SceneTransitionOverlayState *D_00470938;
extern f32 D_0047042C, D_00470430;
extern void FUN_002d2ad0(f32, f32 *, f32 *);
extern void update_scene_transition_overlay_timer_and_controls(void *);

void advance_scene_transition_overlay(void *task_context)
{
    SceneTransitionTaskCallbackSlot *task = task_context;
    f32 backdrop_offset[4], backdrop_extent[4], marker[4], shift[4], extent[4];
    SceneTransitionOverlayState *state = D_00470938;
    SceneTransitionOverlayState *current;
    f32 progress;

    backdrop_offset[0] = 0.0f;
    backdrop_offset[1] = 40.0f;
    backdrop_offset[2] = 1.0f;
    backdrop_offset[3] = 1.0f;
    backdrop_extent[0] = 540.0f;
    backdrop_extent[1] = 128.0f;
    backdrop_extent[2] = 1.0f;
    backdrop_extent[3] = 1.0f;
    FUN_002d2ad0(state->transition_progress, backdrop_offset, backdrop_extent);

    marker[0] = D_0047042C / 2.0f;
    marker[1] = D_00470430 / 2.0f - 30.0f;
    marker[2] = 80.0f;
    current = D_00470938;
    marker[3] = 1.0f;
    emit_scene_runtime_resource_quad(current->resource_header, 4, 0x80000, marker);

    shift[1] = 256.0f;
    shift[0] = 0.0f;
    extent[0] = 80.0f;
    shift[2] = 1.0f;
    extent[1] = 44.0f;
    current = D_00470938;
    shift[3] = 1.0f;
    extent[2] = 1.0f;
    extent[3] = 1.0f;
    render_scene_transition_overlay(current->resource_header, current->vertical_selection, shift, extent);

    state->transition_progress += 0.05f;
    progress = state->transition_progress;
    if (!(progress <= 1.0f)) {
        void (*callback)(void *) = update_scene_transition_overlay_timer_and_controls;
        state->transition_progress = 1.0f;
        state->elapsed_time = 0.0f;
        if (!callback) callback = 0;
        task->callback = callback;
    }
}

