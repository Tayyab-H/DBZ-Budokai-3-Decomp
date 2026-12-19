#ifndef DBZ3_CHARACTER_RENDER_SELECTOR_QUERY_H
#define DBZ3_CHARACTER_RENDER_SELECTOR_QUERY_H

#include <stdint.h>

/* Target 0x001DF8F0. A zero record_base selects the active render-record
 * array; a nonzero value queries one render record. */
int32_t query_character_render_selector(int32_t record_base,
                                        int32_t selector);

#endif
