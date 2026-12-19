#ifndef DBZ3_CHARACTER_ACTION_CALLBACKS_H
#define DBZ3_CHARACTER_ACTION_CALLBACKS_H

#include <stdint.h>

typedef struct CharacterActionPairCallbackArgument {
    void *first_character;
    void *second_character;
} CharacterActionPairCallbackArgument;

void emit_character_pair_index_event_0x12(
    CharacterActionPairCallbackArgument *argument);
void initialize_character_action_callback_record(uint32_t *record);
void register_character_action_script_thread(void *callback_record);
void prepare_character_pair_action_state(const uint32_t pair[2]);
void begin_character_pair_action_mode(const uint32_t pair[2]);
void position_character_pair_for_action(const uint32_t pair[2]);
void run_character_action_callback_7(void);

#endif
