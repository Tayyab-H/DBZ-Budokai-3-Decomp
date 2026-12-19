#ifndef DBZ3_RENDER_SCALAR_STATE_H
#define DBZ3_RENDER_SCALAR_STATE_H

#include <stdint.h>

/* Shared ELF globals; their original source names are not available. */
extern volatile float g_render_scalar_value; /* 0x00470088 */
extern volatile int8_t g_render_quality_mode; /* 0x004703F4 */

void set_render_scalar_value(float value);
float get_render_scalar_value(void);

#endif
