#include "character_animation_event_queue.h"
#include "character_animation_state.h"
#include <stdint.h>

void update_character_animation_event_state_bit_40(float previous_time, float next_time, const CharacterAnimationEventGroup *event_group)
{
  int16_t *bits;
  int8_t on;
  int16_t f;
  int index = 0;
  short count = event_group->record_count;
  while ((index < count) && ((float)(unsigned int)event_group->records[index].encoded_time <= previous_time)) {
    ++index;
  }
  if (index < count) {
    while ((index < event_group->record_count) && ((float)(unsigned int)event_group->records[index].encoded_time <= next_time)) {
      on = *((const int8_t *)&event_group->records[index] + 3);
      if (on != 0) {
        bits = (int16_t *)((char *)g_current_character_animation_event_records + 0x1C4);
        f = *bits;
        *bits = f | 0x40;
      } else {
        bits = (int16_t *)((char *)g_current_character_animation_event_records + 0x1C4);
        f = *bits;
        *bits = f & ~0x40;
      }
      ++index;
    }
  }
}
