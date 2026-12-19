#include "character_animation_script_actions.h"

#include "character_animation_state.h"

#include <stdint.h>

/* Target 0x001CAFB0. Forward the task's animation state and track selection
 * to the shared animation-track selector. */
void update_character_animation_play_thread(void *task_record)
{
    const uint8_t *task = (const uint8_t *)task_record;
    const uint32_t *request_fields = (const uint32_t *)(const void *)
        (task + 0x3cu);

    select_character_animation_track(
        (void *)(uintptr_t)request_fields[0], request_fields[1], 0);
}
