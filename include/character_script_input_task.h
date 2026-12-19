#ifndef DBZ3_CHARACTER_SCRIPT_INPUT_TASK_H
#define DBZ3_CHARACTER_SCRIPT_INPUT_TASK_H

#include <stdint.h>

typedef struct CharacterScriptInputTaskPayload {
    void *character_state;
    int32_t callback_index;
    int32_t callback_argument;
    int32_t reserved;
} CharacterScriptInputTaskPayload;

void stop_character_script_input_task(void *character_state);
void start_character_script_input_task(void *character_state,
                                       int32_t callback_index,
                                       int32_t callback_argument);
void dispatch_character_script_input_task(void *task_record);
int32_t process_character_script_input_callback_00(
    CharacterScriptInputTaskPayload *payload);
int32_t process_character_script_input_callback_01(
    CharacterScriptInputTaskPayload *payload);
int32_t process_character_script_input_callback_02(
    CharacterScriptInputTaskPayload *payload);
int32_t process_character_script_input_callback_03(
    CharacterScriptInputTaskPayload *payload);
int32_t process_character_script_input_callback_04(
    CharacterScriptInputTaskPayload *payload);
int32_t process_character_script_input_callback_05(
    CharacterScriptInputTaskPayload *payload);

#endif
