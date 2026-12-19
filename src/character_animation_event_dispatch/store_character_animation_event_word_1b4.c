#include "character_animation_event_queue.h"
#include "character_animation_state.h"

#include <stdint.h>

extern float decode_character_animation_event_time(uint16_t encoded_time);


extern void set_event_state_mask_for_flags(
    CharacterAnimationEventQueue *queue,
    const CharacterAnimationEventRecord *event_record);


/* Target 0x001D03E0. Process event records in the (previous, next] time window. */
void dispatch_character_animation_events_between_times(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);


/* Target 0x001D0990. Route an event ID to its matching context group. */
void dispatch_character_animation_callback_for_event_id(
    float next_time, void *event_record_state,
    const void *animation_context, uint32_t callback_id);


/* Target 0x001CFF90 (callback table entry 5). */
void apply_character_animation_event_state_changes(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);


void update_character_animation_event_state_bit_20(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);


void update_character_animation_event_state_bit_40(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);


void store_character_animation_event_word_1b8(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);


void store_character_animation_event_word_1b4(float previous_time, float next_time, const CharacterAnimationEventGroup *event_group)
{
  CharacterAnimationEventQueue *new_var;
  int index = 0;
  short count = event_group->record_count;
  while ((index < count) && (((float) ((unsigned int) event_group->records[index].encoded_time)) <= previous_time))
  {
    ++index;
  }

  if (index < count)
  {
    while ((index < event_group->record_count) && (((float) ((unsigned int) event_group->records[index].encoded_time)) <= next_time))
    {
      new_var = (CharacterAnimationEventQueue *) g_current_character_animation_event_records;
      *(float *) &new_var->event_parameter_1b4 = *(float *) &event_group->records[index].value;
      ++index;
    }

  }
}




void update_character_animation_event_byte_parameter_slot(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);


/* Target 0x001CFB80 (callback table entry 7; switch cases are table indices 12-21). */
void append_character_animation_event_parameters(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);

