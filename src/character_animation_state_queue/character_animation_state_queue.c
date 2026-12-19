#include <stdint.h>

/* Target 0x001D9B20. Reset the 64-entry halfword queue cursors. */
void reset_character_animation_state_queue(void *character_state)
{
    uint8_t *const state = (uint8_t *)character_state;
    *(uint8_t *)(void *)(state + 0x19e6u) = 0;
    *(uint8_t *)(void *)(state + 0x19e7u) = 0;
}

/* Target 0x001D9AB0. Queue a signed halfword value in a 64-entry ring. */
void enqueue_character_animation_state_value(
    void *character_state, int32_t requested_value);


/* Target 0x001D9BF0. Reset the 32-entry word queue cursors. */
void reset_character_animation_word_queue(void *character_state)
{
    uint8_t *const state = (uint8_t *)character_state;
    *(uint8_t *)(void *)(state + 0x1964u) = 0;
    *(uint8_t *)(void *)(state + 0x1965u) = 0;
}

/* Target 0x001D9B30. Append the current word and report whether it was queued. */
int32_t enqueue_character_animation_word_and_report_duplicate(
    void *character_state);

