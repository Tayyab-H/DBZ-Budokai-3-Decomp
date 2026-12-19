#include "character_animation_state.h"

#include <stdint.h>

extern void FUN_001e9b00(int32_t mode, int32_t command,
                         uint32_t selection_mask, void *output_record,
                         float offset, float scale);

/* Target 0x001E3240. Start command 0x52 only when no request is pending. */
void begin_character_animation_command_52_if_idle(void *character_state)
{
    uint8_t *state = (uint8_t *)character_state;

    if (*(const int32_t *)(const void *)(state + 0x1a94u) > 0)
        return;

    FUN_001e9b00(1, 0x52, 0, state + 0x1a90u, 0.0f, 1.0f);
}
