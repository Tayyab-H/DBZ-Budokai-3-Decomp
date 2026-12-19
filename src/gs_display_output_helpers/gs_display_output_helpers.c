#include "gs_display_mode.h"

extern void FUN_0012fbb0(void);
extern int32_t wait_or_read_vif1_gif_busy_flags(
    int32_t query_status,
    int32_t observed_unused_argument);

/* 0x00148270: reset display allocation state, wait for GIF idle, then reapply. */
void apply_gs_display_configuration(GsDisplayOutputConfiguration *configuration)
{
    FUN_0012fbb0();
    (void)wait_or_read_vif1_gif_busy_flags(0, 0);
    initialize_gs_output_configuration(configuration);
}

/* 0x001482C0: select one of two repeated 64-bit display-packet values. */
void set_gs_display_output_option(uint32_t option);

