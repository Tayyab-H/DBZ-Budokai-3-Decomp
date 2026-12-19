#include <stdint.h>

#include "character_render_component_requests.h"
#include "character_render_slot_status.h"
#include "character_resource_context.h"

uint32_t character_render_slot_status(void *character_state, int32_t slot_index)
{
  uint8_t *state = (uint8_t *) character_state;
  const CharacterResourceContext *context = ((const CharacterResourceContext * const *) (state + 0x1db8u))[slot_index];
  const CharacterRenderComponentRequestSlot *request_slot;
  uint32_t a;
  uint32_t b;
  if (context == 0)
  {
    a = 1;
  }
  else
  {
    a = is_character_resource_context_ready(context) ? 2 : 0;
  }
  if (a == 0)
  {
    return 0;
  }
  request_slot = (const CharacterRenderComponentRequestSlot *) ((state + 0x1df8u) + slot_index * sizeof(CharacterRenderComponentRequestSlot));
  if ((request_slot->payload == 0) && (request_slot->request != 0))
  {
    b = (*((const int16_t *) (((const uint8_t *) request_slot->request) + 4u)) == 3) ? 2u : 0u;
  }
  else
  {
    b = 1;
  }
  if (b == 0)
  {
    return 0;
  }
  return ((int32_t) b < (int32_t) a) ? a : b;
}
