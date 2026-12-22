#ifndef DBZ3_RENDER_VERTEX_PACKET_H
#define DBZ3_RENDER_VERTEX_PACKET_H

#include <stdint.h>

void emit_transformed_render_vertex(const float position[4],
                                    const float modulation[4],
                                    const float texture_coordinate[4]);
void append_modulated_vu_render_record(const float position[4],
                                      const float modulation[4]);
void append_two_modulated_vu_render_records(const float position_a[4],
                                           const float modulation_a[4],
                                           const float position_b[4],
                                           const float modulation_b[4]);
void append_two_projected_render_records(const float position_a[4],
                                        const float position_b[4]);

#endif
