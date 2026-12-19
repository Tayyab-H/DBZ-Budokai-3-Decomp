#include "character_animation_state.h"

#include <math.h>
#include <stdint.h>

/* Target 0x001E3900. Both stores are unconditional; +0x1354 is expected to
 * point at the linked character object on this path. */
void set_character_pair_motion_scale_to_one(void *character_state);


/* Target 0x001E3920. The byte is sign-extended by the target's LB load. */
int32_t get_character_state_flag_2012(void *character_state)
{
    return (int32_t)*(int8_t *)(void *)((uint8_t *)character_state + 0x2012u);
}

/* Target 0x001E3930. CVT.W.S/CVT.S.W rounds using the active FCSR mode and
 * converts out-of-range or non-finite results through the MIPS indefinite
 * integer value. The field meaning and exceptional FCSR effects are open. */
void round_character_state_value_and_set_flag_2012(void *character_state);

