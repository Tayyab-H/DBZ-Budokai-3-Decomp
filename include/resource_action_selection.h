#ifndef DBZB3_RESOURCE_ACTION_SELECTION_H
#define DBZB3_RESOURCE_ACTION_SELECTION_H

#include <stdint.h>

/* Selects a weighted action record from the resource script associated with
 * the character slot encoded in event_context. Returns the target's -2
 * sentinel when no script/eligible record is available. */
int16_t select_character_resource_action(void *event_context);

/* Advance the selected action script until it returns, waits, or starts an
 * indexed action. The event record's unknown fields are kept in its source. */
int16_t advance_character_resource_action_script(void *event_context);

/* Adjacent weighted transitions in the same per-character action record. */
int32_t try_enter_character_resource_action_mode_6(void *character_context);
int32_t update_character_resource_action_mode(void *character_context);

#endif
