#include "character_animation_state.h"
#include "render_data_context.h"
#include <stdint.h>
#include "character_animation_meta_control.h"
#include "character_animation_distance_delta.h"
int32_t select_character_meta_control_target_index(void *character_state)
{
    uint8_t *state = character_state;
    int32_t current = *(int32_t *)(state + 0xBA4);
    int32_t offset;
    const int32_t forced_script_mode = 2;
    if (current <= 0) return current;
    if (*(const int8_t *)(state + 0x200F) == forced_script_mode) {
        current = *(int32_t *)(state + 0x1A48);
        goto init;
    }
    if (*(int8_t *)(state + 0x1FF8) == -1) goto init;
    if (apply_character_animation_distance_delta(1000.0f, character_state, (uint32_t)forced_script_mode)) return current;
    goto init;
loop:
    {
        uint8_t *entry = *(uint8_t * volatile *)(state + 0x1CF8) + offset + 0xD4;
        if (*(int8_t *)(state + 0x1FDC + current)) {
            int32_t type = *(int8_t *)(entry + 6);
            if (type == 7 || (uint32_t)(type - 3) <= 2) goto done;
        }
    }
    offset -= 20;
    --current;
test:
    if (current > 0) goto loop;
done:
    {
        uint8_t *transition = *(uint8_t **)(state + 0x1CF4);
        int32_t minimum = *(int16_t *)(transition + 0x16);
        if (current < minimum) current = minimum;
    }
    current = current < *(int32_t *)(state + 0xBA4) ? current : *(int32_t *)(state + 0xBA4);
    return current;
init:
    offset = current * 20;
    goto test;
}
