#include "character_animation_state.h"

#include <stdint.h>

extern void FUN_00144430(void *request_state);

/* Target 0x001E3200. Release the request record only while its signed count
 * is positive, then clear that count. */
void release_character_animation_pending_request(void *character_state)
{
  uint8_t *state = (uint8_t *) character_state;
  if ((*((const int32_t *) ((const void *) (state + 0x1a94u)))) <= 0)
  {
    return;
    *((int32_t *) ((void *) (state + 0x1a94u))) = 0;
  }
  FUN_00144430(state + 0x1a90u);
  *((int32_t *) ((void *) (state + 0x1a94u))) = 0;
}


