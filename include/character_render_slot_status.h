#ifndef DBZ3_CHARACTER_RENDER_SLOT_STATUS_H
#define DBZ3_CHARACTER_RENDER_SLOT_STATUS_H

#include <stdint.h>

/* Target 0x001C8780. Combines render-context and component-request readiness. */
uint32_t character_render_slot_status(void *character_state,
                                      int32_t slot_index);

#endif
