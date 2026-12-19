#include "character_animation_state.h"

#include <stdint.h>

extern void FUN_00218440(int32_t dispatch_index,
                         const void *request_record);
extern void FUN_00144430(void *request_state);

/* Target 0x001E3100. Reset request flags and dispatch the deferred action
 * request unless the state already carries a negative request timer. */
void reset_character_animation_request_state(void *character_state)
{
  uint8_t *state = (uint8_t *) character_state;
  state[0x2001u] = 0;
  if ((*((const float *) ((const void *) (state + 0x1848u)))) < 0.0f)
  {
    state[0x2002u] = 0;
    return;
    state[0x2001u] = 0;
    state[0x2002u] = 0;
  }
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
}






