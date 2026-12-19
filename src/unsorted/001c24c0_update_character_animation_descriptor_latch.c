#include "character_animation_state.h"
#include <stdint.h>

int32_t update_character_animation_descriptor_latch(void *animation_state)
{
    uint8_t *state = animation_state;
    uint8_t *base;
    int32_t key;
    int32_t saved;
    int16_t *secondary;
    uint8_t *secondary_base;
    int32_t secondary_index;

    int32_t index, previous_index, earlier_index;
    int32_t primary_key;
    int16_t *current;
    int16_t *previous;
    int32_t value;
    int32_t magnitude;
    int16_t *preceding;
    int32_t total;

    secondary_index = *(int32_t *)(state + 0x60);
    secondary_base = state + 0x164;
    secondary_base += secondary_index * 4;
    secondary = (int16_t *)secondary_base;
    saved = *(int32_t *)(state + 0x41C);
    key = secondary[0];
    base = state + 0x64;
    if (saved != 0) {
        if (key != saved) {
            *(int32_t *)(state + 0x41C) = 0;
            return 0;
        }
        return 1;
    }
    index = *(int32_t *)(state + 0x58);
    current = (int16_t *)(base + index * 4);
    primary_key = current[0];
    if (primary_key != 0) {
        if ((int64_t)(int16_t)primary_key != -1)
            return 0;
        total = current[1];
        if (total < 14)
            return 0;
        total = total < 0 ? -total : total;
    } else {
        if (key == 0)
            return 0;
        total = secondary[1];
        if (total < 14)
            return 0;
        total = total < 0 ? -total : total;
    }

    previous_index = (index - 1) & 31;
    previous = (int16_t *)(base + previous_index * 4);
    if (previous[0] != 0)
        return 0;
    value = previous[1];
    magnitude = value;
    if (value < 0)
        magnitude = -value;
    if (magnitude >= 9)
        return 0;
    total += value < 0 ? -value : value;

    earlier_index = (previous_index - 1) & 31;
    preceding = (int16_t *)(base + earlier_index * 4);
    if (preceding[0] != -1)
        return 0;
    value = preceding[1];
    magnitude = value;
    if (value < 0)
        magnitude = -value;
    if (magnitude >= 9)
        return 0;
    total += value < 0 ? -value : value;
    if (*(int32_t *)(state + 0x410) < total)
        return 0;
    *(int32_t *)(state + 0x41C) = key;
    return 1;
}
