#ifndef DBZ3_RENDER_PACKET_BATCH_H
#define DBZ3_RENDER_PACKET_BATCH_H

#include <stdint.h>

/* Appends one 16-byte packet using the live VU vf20/vf21 transform state. */
void append_vu_transform_packet(const float vector[4]);

/* Stores the requested state and emits the target's mode-dependent packet. */
void emit_render_packet_state(int32_t requested_state);

/* Writes the accumulated record counts and queues the pending DMA packet. */
void flush_render_packet_batch(void);

#endif
