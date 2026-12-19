/* Behavior-level source for the Global scene/effect callback path. */
#include <stdint.h>
#include <string.h>

#include "callback_record_registry.h"
#include "global_callback_record.h"

/* Target 0x001F7210 deduplicates and registers a Global callback record. */
void register_global_callback_record(void *context_record);


/* Target 0x001F7470 converts a shared-context index to a record pointer. */
void register_global_callback_record_for_context_index(uint32_t context_index)
{
    uint32_t context_record_address =
        *(uint32_t *)(uintptr_t)DBZ3_ADDR_GLOBAL_CONTEXT_RECORDS +
        context_index * 0x20u;

    register_global_callback_record(
        (void *)(uintptr_t)context_record_address);
}
