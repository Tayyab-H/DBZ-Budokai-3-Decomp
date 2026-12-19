#ifndef DBZB3_CHARACTER_MOTION_CONSTRAINTS_H
#define DBZB3_CHARACTER_MOTION_CONSTRAINTS_H

#include <stdint.h>

/* Target 0x001DC3E0. Updates five height channels and their motion chains.
 * The containing character object layout is still represented by offsets. */
void update_character_motion_constraint_heights(void *character_context);
/* Target 0x001E8640; updates selected cached positions from motion matrices. */
void apply_masked_motion_matrix_offsets(void *constraint_state,
                                        uint32_t selection_mask);

#endif
