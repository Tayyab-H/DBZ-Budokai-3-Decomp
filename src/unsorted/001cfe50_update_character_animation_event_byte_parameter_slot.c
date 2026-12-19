#include "character_animation_event_queue.h"
#include "character_animation_state.h"
#include <stdint.h>

void update_character_animation_event_byte_parameter_slot(float previous_time, float next_time, const CharacterAnimationEventGroup *event_group)
{
  uint32_t payload;
  const uint32_t *param;
  CharacterAnimationEventQueue *q;
  int index = 0;
  short count = event_group->record_count;
  while ((index < count) && ((float)(unsigned int)event_group->records[index].encoded_time <= previous_time)) {
    ++index;
  }
  if (index < count) {
    while ((index < event_group->record_count) && ((float)(unsigned int)event_group->records[index].encoded_time <= next_time)) {
      param = &event_group->records[index].value;
      switch (*param) {
      case 0: payload = param[1];
        q = (CharacterAnimationEventQueue *)g_current_character_animation_event_records;
        q->event_parameter_bytes[0] = payload;
        break;
      case 1: payload = param[1];
        q = (CharacterAnimationEventQueue *)g_current_character_animation_event_records;
        q->event_parameter_bytes[1] = payload;
        break;
      case 2: payload = param[1];
        q = (CharacterAnimationEventQueue *)g_current_character_animation_event_records;
        q->event_parameter_bytes[2] = payload;
        break;
      }
      ++index;
    }
  }
}
