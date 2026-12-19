#ifndef DBZ3_FADE_EXPIRY_H
#define DBZ3_FADE_EXPIRY_H

#include <stdint.h>

typedef void (*fade_expiry_value_callback)(float value);

void begin_fade_increment(int32_t fade_mode,
                          fade_expiry_value_callback per_frame_callback);
void begin_fade_increment_and_set_ready(
    int32_t fade_mode, fade_expiry_value_callback per_frame_callback);

#endif
