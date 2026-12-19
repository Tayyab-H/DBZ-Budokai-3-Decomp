#include "character_animation_event_condition.h"
#include "character_action_event_metadata.h"
#include "character_animation_distance_delta.h"

#include <stdint.h>

extern int32_t FUN_001dfa90(void *character_state, int32_t event_index);

/* Target 0x001DF420. Check the event record, its distance threshold, and the
 * state-index mask before allowing the event to proceed. */
int32_t test_character_animation_event_condition(void *character_state, int32_t event_index, uint32_t flags)
{
  uint8_t *character = (uint8_t *) character_state;
  uint32_t row_offset = ((uint32_t) event_index) * 0x28u;
  uint8_t *event_record = g_character_action_metadata_records + row_offset;
  if (FUN_001dfa90(character_state, event_index) < 1)
  {
    return 0;
  }
  if ((event_record[0x0bu] & 0x02u) == 0)
  {
    flags |= 3u;
  }
  {
    int32_t threshold = ((int32_t) event_record[0x0fu]) * 100;
    if (apply_character_animation_distance_delta((float) threshold, character_state, flags) == 0)
    {
      return 0;
    }
  }
  {
    uint32_t state_index = *((uint32_t *) (character + 0xba4u));
    unsigned char state_bit = (row_offset = 1u) << state_index;
    return (((uint32_t) event_record[0x0eu]) & state_bit) != 0;
  }
}

