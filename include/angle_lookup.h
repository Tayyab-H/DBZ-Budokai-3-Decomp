#ifndef DBZB3_ANGLE_LOOKUP_H
#define DBZB3_ANGLE_LOOKUP_H

#include <stdint.h>

#ifndef DBZ3_ADDR_SINE_QUARTER_TABLE_ALIAS
#define DBZ3_ADDR_SINE_QUARTER_TABLE_ALIAS 0x203F0940u
#endif

void lookup_phase_sine_cosine(uint32_t phase, float *sine, float *cosine);

#endif
