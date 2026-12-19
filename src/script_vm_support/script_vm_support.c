#include "script_vm.h"

#include "audio_routes.h"
#include "callback_record_registry.h"
#include "effect_track_updates.h"

#include <string.h>

#define TARGET_WORD(address) (*(uint32_t *)(uintptr_t)(address))

extern void FUN_0013c580(uint32_t allocation_address);

/* Target entry 0x00218960: test the route index stored at record offset +8. */
uint32_t script_audio_route_state_probe(const uint32_t *record_fields)
{
    int32_t route_index;

    route_index = (int32_t)record_fields[2];
    if (route_index >= 0) {
        return (uint32_t)audio_routes_all_report_state_3(route_index);
    }
    return 0;
}

extern uint32_t g_script_vm_action_word_00470734;

/* Target entry 0x00248350 stores A0 to this word in its return delay slot. */
void store_global_word_00470734(uint32_t value)
{
    g_script_vm_action_word_00470734 = value;
}

/* Target entry 0x002cf010: release optional resources through the context
 * pointer stored at callback argument +0x10. */
void cleanup_script_global_action_context(void *callback_context);


/* Target entry 0x002cf070: create the named global action record used by
 * script opcode 0x85. The update callback's behavior remains open. */
void register_script_global_action(void);

