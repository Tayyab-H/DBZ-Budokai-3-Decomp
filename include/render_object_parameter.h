#ifndef DBZ3_RENDER_OBJECT_PARAMETER_H
#define DBZ3_RENDER_OBJECT_PARAMETER_H

#include <stdint.h>

/* Target entry 0x0013C500. */
void apply_render_parameter_pair_if_second_nonzero(uint32_t object_address,
                                                    float first_value,
                                                    float second_value);

#endif
