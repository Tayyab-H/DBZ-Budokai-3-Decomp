#ifndef DBZ3_RENDER_PACKET_RECORD_H
#define DBZ3_RENDER_PACKET_RECORD_H

#include <stdint.h>

#ifndef DBZ3_ADDR_RENDER_PACKET_CURSOR
#define DBZ3_ADDR_RENDER_PACKET_CURSOR 0x00470228u
#endif
#ifndef DBZ3_ADDR_RENDER_PACKET_COUNT_A
#define DBZ3_ADDR_RENDER_PACKET_COUNT_A 0x00470290u
#endif
#ifndef DBZ3_ADDR_RENDER_PACKET_COUNT_B
#define DBZ3_ADDR_RENDER_PACKET_COUNT_B 0x00470294u
#endif
#ifndef DBZ3_ADDR_RENDER_PACKET_COUNT_C
#define DBZ3_ADDR_RENDER_PACKET_COUNT_C 0x00470298u
#endif

void append_render_packet_record(uint32_t packet_word,
                                 int8_t inverted_byte_source);

#endif
