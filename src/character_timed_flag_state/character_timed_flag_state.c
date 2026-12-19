#include "character_animation_state.h"
#include "render_data_context.h"

#include <stdint.h>

/* Target 0x001C7590. The helper's input mask is restricted to the high byte. */
void clear_character_action_state_flags(void *character_state,
                                        uint32_t requested_flags);


/* Target 0x001C75B0. The helper's input mask is restricted to the high byte. */
void set_character_action_state_flags(void *character_state,
                                      uint32_t requested_flags);


/* Target 0x001E3950. Tick an active timed state using the shared frame step. */
void update_character_timed_flag_state(void *character_state);


/* Target 0x001E39B0. Stop the timed state and clear its state-word bit. */
void stop_character_timed_flag_state(void *character_state)
{
    uint8_t *state = (uint8_t *)character_state;

    state[0x2011u] = 0;
    *(float *)(void *)(state + 0x185Cu) = 0.0f;
    clear_character_action_state_flags(character_state, 0x4000u);
}

/* Target 0x001E39C0. Start the state with a 30-unit countdown. */
void start_character_timed_flag_state(void *character_state)
{
    uint8_t *state = (uint8_t *)character_state;
    void *linked_state;

    state[0x2011u] = 1;
    *(float *)(void *)(state + 0x185Cu) = 30.0f;
    state[0x2012u] = 0;
    linked_state = (void *)(uintptr_t)
        *(uint32_t *)(void *)(state + 0x1354u);
    ((uint8_t *)linked_state)[0x2012u] = 0;
    set_character_action_state_flags(character_state, 0x4000u);
}


