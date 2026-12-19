#ifndef DBZ3_RESOURCE_TRANSLATION_CONTEXT_H
#define DBZ3_RESOURCE_TRANSLATION_CONTEXT_H

#include <stdint.h>

void set_resource_translation_context(const void *resource_header,
                                      uint32_t relocated_base);
void relocate_resource_header_contents(void *resource_header);
uint32_t get_resource_header_entry(const void *resource_header, int32_t index);

#endif
