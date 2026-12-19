#include "character_animation_state.h"

#include <stdint.h>
#include <string.h>

/* Target 0x001E8630. Copy 0x160 bytes from the source block to the
 * adjacent destination beginning at source + 0x160. */
void *copy_animation_state_block_to_adjacent_backup(void *source_block);


/* Target 0x001E4F40. Preserve the animation record block and mirror the
 * three current 16-byte vectors into their adjacent cached slots. */
void snapshot_character_animation_cached_state(void *animation_state)
{
  uint8_t *dst;
  uint8_t *src;
  uint8_t *state = (uint8_t *) animation_state;
  (void) copy_animation_state_block_to_adjacent_backup(state + 0x650u);
  src = state + 0x40u;
  dst = state + 0x50u;
  /* VU0 macro code */
  asm {
    lqc2 vf1, 0(src)
    sqc2 vf1, 0(dst)
  }
  src = state + 0x60u;
  dst = state + 0x70u;
  /* VU0 macro code */
  asm {
    lqc2 vf1, 0(src)
    sqc2 vf1, 0(dst)
  }
  src = state + 0x80u;
  dst = state + 0x90u;
  /* VU0 macro code */
  asm {
    lqc2 vf1, 0(src)
    sqc2 vf1, 0(dst)
  }
}



/* Target 0x001E4800. Preserve the current three phase words for the paired
 * animation-state update. */
void snapshot_character_animation_phase_values(void *animation_state);

