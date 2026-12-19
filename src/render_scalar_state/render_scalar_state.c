#include "render_scalar_state.h"

/* Target 0x0029D800. Negative inputs select the mode-specific default;
 * unordered (NaN) inputs pass through unchanged, as in the target FPU test. */
void set_render_scalar_value(float value);


/* Target 0x0029D850 returns the currently stored render scalar unchanged. */
float get_render_scalar_value(void)
{
    return g_render_scalar_value;
}
