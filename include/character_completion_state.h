#ifndef DBZ3_CHARACTER_COMPLETION_STATE_H
#define DBZ3_CHARACTER_COMPLETION_STATE_H

#include <stdint.h>

void process_character_animation_selection_events(void *character_state);
int32_t update_character_completion_state(void *character_state);

#endif
