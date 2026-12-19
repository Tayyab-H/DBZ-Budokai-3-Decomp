#ifndef DBZB3_CHARACTER_HEALTH_DELTA_H
#define DBZB3_CHARACTER_HEALTH_DELTA_H

#include <stdint.h>

/* Signed health change plus behavior flags. The current/max-health field
 * interpretation is inferred from the character initializer and callers. */
int32_t apply_character_health_delta(void *character_state,
                                     int32_t requested_delta,
                                     uint32_t behavior_flags);

#endif
