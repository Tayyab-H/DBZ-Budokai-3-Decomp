#ifndef DBZ3_GLOBAL_CALLBACK_RECORD_H
#define DBZ3_GLOBAL_CALLBACK_RECORD_H

#include <stdint.h>

#ifndef DBZ3_ADDR_GLOBAL_CALLBACK_NAME
#define DBZ3_ADDR_GLOBAL_CALLBACK_NAME 0x004698b0u
#endif

/* Target 0x001F7210 registers one Global record; target 0x001F7470 is its
 * shared-context-index wrapper. */
void register_global_callback_record(void *context_record);
void register_global_callback_record_for_context_index(uint32_t context_index);

#endif
