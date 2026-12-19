#include "scene_transition_state.h"
extern void FUN_002d2ad0(float, float *, float *);
extern void update_scene_transition_overlay_from_input(void *);
void advance_scene_transition_overlay_to_input_phase(void *task_context)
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
  resource_parameters[1] = 256.0f;
  resource_parameters[2] = 1.0f;
  resource_parameters[3] = 1.0f;
  FUN_002d2ad0(state->transition_progress, transition_parameters, resource_parameters);
  progress = state->transition_progress + ((0, 0.05f));
  state->transition_progress = progress;
  if (progress > 1.0f)
  {
    void (*callback)(void *) = update_scene_transition_overlay_from_input;
    state->transition_progress = 1.0f;
    if (!callback)
    {
      callback = 0;
    }
    task->callback = callback;
  }
}

