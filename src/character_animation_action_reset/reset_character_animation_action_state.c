#include "character_animation_state.h"
#include "collision_surface_dispatch.h"
#include "tcb_scheduler.h"

#include <stdint.h>

extern void FUN_00218440(int32_t dispatch_index, const void *request_record);
extern void FUN_00144430(void *request_state);

/* Target 0x001E3460. Reset playback and retire action-owned callback/request
 * state while preserving the action-specific cleanup gates. */
void reset_character_animation_action_state(void *character_state)
{
  uint8_t *state = (uint8_t *) character_state;
  int16_t action;
  reset_character_animation_playback(state + 0x650u);
  state[0x2001u] = 0;
  if ((*((const float *) ((const void *) (state + 0x1848u)))) < 0.0f)
  {
    state[0x2002u] = 0;
  }
  else
  {
    struct ActionRequestRecord
    {
      uint8_t unknown_prefix[0x0c];
      int32_t request_kind;
      uint32_t character_context;
      int32_t selector;
      uint8_t unknown_suffix[0x14];
    } request;
    *((float *) ((void *) (state + 0x1848u))) = -1.0f;
    request.character_context = *((const uint32_t *) ((const void *) (state + 0x1350u)));
    request.selector = (int32_t) (*((const int8_t *) ((const void *) (state + 0x200du))));
    request.request_kind = 2;
    FUN_00218440(9, &request);
    FUN_00144430(state + 0x1a80u);
  }
  action = *((const int16_t *) ((const void *) (state + 0xcacu)));
  if (action != 4)
  {
    tcb_record *task = (tcb_record *) ((uintptr_t) (*((const uint32_t *) ((const void *) (state + 0x1ab0u)))));
    if (task != 0)
    {
      retire_tcb_record(task);
      *((uint32_t *) ((void *) (state + 0x1ab0u))) = 0;
      apply_collision_scene_action(*((const int32_t *) ((const void *) (state + 0x1350u))), 9);
    }
  }
  action = *((const int16_t *) ((const void *) (state + 0xcacu)));
  if (((action != 6) && (action != 0x0b)) && ((*((const int32_t *) ((const void *) (state + 0x1a94u)))) > 0))
  {
    FUN_00144430(state + 0x1a90u);
    *((uint32_t *) ((void *) (state + 0x1a94u))) = 0;
  }
}




