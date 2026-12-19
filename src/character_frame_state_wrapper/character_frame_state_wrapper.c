#include "character_animation_state.h"

#include <stdint.h>

/* Target 0x001E3430. Advance the primary embedded frame state, then restore
 * the parent character's observed unit scale value. */
void advance_character_frame_state_with_unit_scale(
    void *character_state, int32_t preserve_terminal_state)
{
    uint8_t *state = (uint8_t *)character_state;

    advance_character_animation_frame_state(state + 0x650u,
                                             preserve_terminal_state);
    *(float *)(void *)(state + 0x184cu) = 1.0f;
}
