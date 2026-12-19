#include "character_animation_state.h"

#include <stdint.h>
#include <string.h>

/* Target 0x001E8630. Copy 0x160 bytes from the source block to the
 * adjacent destination beginning at source + 0x160. */
void *copy_animation_state_block_to_adjacent_backup(void *source_block)
{
    uint8_t *source = (uint8_t *)source_block;
    uint8_t *destination = source + 0x160u;

    return memcpy(destination, source, 0x160u);
}

/* Target 0x001E4F40. Preserve the animation record block and mirror the
 * three current 16-byte vectors into their adjacent cached slots. */
void snapshot_character_animation_cached_state(void *animation_state);



/* Target 0x001E4800. Preserve the current three phase words for the paired
 * animation-state update. */
void snapshot_character_animation_phase_values(void *animation_state);

