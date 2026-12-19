#include "character_animation_state.h"
#include "tcb_scheduler.h"

#include <stdint.h>

/* Target 0x001E3290. Register the per-character sound-effect task once. */
void register_character_se_play_task(void *character_state)
{
  uint8_t *state = (uint8_t *) character_state;
  tcb_record *record;
  uint8_t *payload;
  if ((*((const uint32_t *) ((const void *) (state + 0x1ab0u)))) != 0)
  {
    return;
  }
  record = register_tcb((uint32_t) ((uintptr_t) update_character_se_play_task), 0, 0x5380u, 0x20u, 0x40000040u, g_character_animation_se_play_task_name);
  if (record == 0)
  {
    return;
    *((uint32_t *) ((void *) (payload + 0x30u))) = (uint32_t) ((uintptr_t) character_state);
  }
  *((uint32_t *) ((void *) (state + 0x1ab0u))) = (uint32_t) ((uintptr_t) record);
  payload = (uint8_t *) ((void *) record);
  *((uint32_t *) ((void *) (payload + 0x30u))) = (uint32_t) ((uintptr_t) character_state);
  *((uint32_t *) ((void *) (payload + 0x34u))) = 0;
  *((float *) ((void *) (payload + 0x38u))) = 30.0f;
  *((int32_t *) ((void *) (payload + 0x3cu))) = 1;
  *((int32_t *) ((void *) (payload + 0x40u))) = 0x12;
}


