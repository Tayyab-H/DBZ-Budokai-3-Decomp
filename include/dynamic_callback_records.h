#ifndef DBZ3_DYNAMIC_CALLBACK_RECORDS_H
#define DBZ3_DYNAMIC_CALLBACK_RECORDS_H

#include <stdint.h>

#ifndef DBZ3_ADDR_DYNAMIC_CALLBACK_NAME
#define DBZ3_ADDR_DYNAMIC_CALLBACK_NAME 0x004698b8u
#endif

void register_dynamic_callback_record_for_index(uint32_t index);
void register_dynamic_callback_records_for_active_context(void);

#endif
