#include <stdint.h>

extern void advance_character_frame_state_with_unit_scale(void *character_state,
                                                           int32_t preserve_terminal_state);

void FUN_001b6820(void *character_state)
{
    advance_character_frame_state_with_unit_scale(character_state, 0);
}
