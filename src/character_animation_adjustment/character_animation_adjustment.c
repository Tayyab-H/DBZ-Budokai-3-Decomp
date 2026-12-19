#include "character_animation_state.h"

#include <stdint.h>

#ifndef DBZ3_ADDR_CHARACTER_ANIMATION_RANDOM_RECORDS
#define DBZ3_ADDR_CHARACTER_ANIMATION_RANDOM_RECORDS 0x0058bbb0u
#endif

extern uint32_t advance_pseudorandom_state(int32_t step_count);

/* Target 0x00235B60. The record stride and fields are observed directly in
 * the target instructions; the record's higher-level meaning is unknown. */
int32_t test_character_animation_random_threshold(void *character);


/* Target 0x001E9250. This gates the table-driven probability test on the
 * signed byte at character +0x1FF8. */
int32_t should_apply_character_animation_random_adjustment(void *character)
{
    if (*(int8_t *)((uint8_t *)character + 0x1ff8u) < 2) {
        return 0;
    }
    return test_character_animation_random_threshold(character);
}

