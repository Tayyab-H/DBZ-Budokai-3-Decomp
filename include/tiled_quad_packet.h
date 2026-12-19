#ifndef DBZ3_TILED_QUAD_PACKET_H
#define DBZ3_TILED_QUAD_PACKET_H

#include <stdint.h>

/* Target 0x00139620. The final four values preserve register arguments that
 * the target forwards to 0x00136E80 before it reuses a3 for the tile depth. */
void emit_tiled_quad_packet(float depth_scale,
                            uint64_t render_flags,
                            uint64_t pass_through_a1,
                            uint64_t resource_index,
                            uint64_t pass_through_a3,
                            uint64_t pass_through_t0);

#endif
