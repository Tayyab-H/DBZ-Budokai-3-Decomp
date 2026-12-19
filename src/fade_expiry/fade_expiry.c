/* Behavior reconstruction of the shared fade-expiry wrapper at 0x001F07E0. */
#include "fade_expiry.h"

extern volatile uint32_t g_fade_ready_004705FC;

void begin_fade_increment_and_set_ready(
    int32_t fade_mode, fade_expiry_value_callback per_frame_callback)
{
    begin_fade_increment(fade_mode, per_frame_callback);
    g_fade_ready_004705FC = 1;
}
