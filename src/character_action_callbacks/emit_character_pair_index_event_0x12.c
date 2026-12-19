#include "character_action_callbacks.h"

#include "character_animation_state.h"
#include "character_pair_link.h"

#include <stdint.h>

#define CHARACTER_ACTION_CALLBACK_4 0x0046A750u
#define CHARACTER_ACTION_SHARED_CONTEXT 0x00470570u

extern void FUN_001F9BB0(int32_t first, int32_t second);
extern void FUN_00215230(int32_t first, int32_t second);
extern void FUN_00214FD0(void);
extern void FUN_00218440(int32_t dispatch_index, const void *request_record);
extern void FUN_00226030(int32_t event_code, const void *event_record);
extern void FUN_00243DE0(int32_t mode, const void *record);
extern void FUN_001DA4C0(void);
extern void FUN_001B0B10(void);
extern void FUN_001B0810(void);

/* Target 0x002366E0, callback-table selector 7. The two five-word payloads
 * only have their final words initialized here; their other fields are
 * populated by the callees or consumed as opaque state. */
void run_character_action_callback_7(void);


/* Target 0x00236750, callback-table selector 6. The pair shape is supported
 * by the two pointer loads at offsets 0 and 4; the +0x1350 fields remain
 * opaque indices rather than named character-state fields. */
void emit_character_pair_index_event_0x12(
    CharacterActionPairCallbackArgument *argument)
{
    uint32_t event_indices[3];

    if (argument == 0)
        return;

    set_character_pair_link(argument->first_character,
                            argument->second_character);
    event_indices[0] = *(const uint32_t *)(const void *)
        ((const uint8_t *)argument->first_character + 0x1350u);
    event_indices[1] = *(const uint32_t *)(const void *)
        ((const uint8_t *)argument->second_character + 0x1350u);
    FUN_00226030(0x12, event_indices);
}

/* Target 0x002367B0, callback-table selector 5. The record's six words are
 * retained as offsets until the source-level record contract is known. */
void initialize_character_action_callback_record(uint32_t *record);

