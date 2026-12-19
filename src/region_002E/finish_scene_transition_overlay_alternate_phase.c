#include <stdint.h>
#include "scene_transition_state.h"

typedef struct TaskRecord TaskRecord;
extern void retire_tcb_record(TaskRecord *);
extern void reconfigure_scene_video_display_mode(int32_t);
extern void FUN_002d2ad0(float, float[4], float[4]);
extern void advance_scene_transition_overlay_to_input_phase(void *);

void finish_scene_transition_overlay_alternate_phase(void *task_context)
{
  SceneTransitionTaskCallbackSlot *task = (SceneTransitionTaskCallbackSlot *) task_context;
  volatile SceneTransitionOverlayState *state = g_scene_transition_overlay_state;
  float transition_parameters[4];
  float resource_parameters[4];
  float progress;
  transition_parameters[0] = 0.0f;
  transition_parameters[1] = 40.0f;
  transition_parameters[2] = 1.0f;
  transition_parameters[3] = 1.0f;
  resource_parameters[0] = 540.0f;
  resource_parameters[1] = 128.0f;
  resource_parameters[2] = 1.0f;
  resource_parameters[3] = 1.0f;
  FUN_002d2ad0(state->transition_progress, transition_parameters, resource_parameters);
  progress = state->transition_progress - 0.05f;
  state->transition_progress = progress;
  if (progress < 0.0f)
  {
    state->transition_progress = 0.0f;
    if (state->vertical_selection == 0)
    {
      retire_tcb_record((TaskRecord *)state->tcb_record_18);
      state->tcb_record_18 = 0;
      state->state_word_08 = 4;
    }
    else
    {
      reconfigure_scene_video_display_mode(0);
      state->vertical_selection = 1;
      state->elapsed_time = 0.0f;
      task->callback = advance_scene_transition_overlay_to_input_phase == 0 ? 0 : advance_scene_transition_overlay_to_input_phase;
    }
  }
}
