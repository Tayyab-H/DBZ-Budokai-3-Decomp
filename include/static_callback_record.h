#ifndef DBZ3_STATIC_CALLBACK_RECORD_H
#define DBZ3_STATIC_CALLBACK_RECORD_H

#include <stdint.h>

#ifndef DBZ3_ADDR_STATIC_CALLBACK_NAME
#define DBZ3_ADDR_STATIC_CALLBACK_NAME 0x004698c8u
#endif

void register_static_callback_record_for_index(uint32_t index);

#endif
