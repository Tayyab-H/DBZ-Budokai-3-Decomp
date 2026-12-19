#ifndef DBZB3_RENDER_DATA_CONTEXT_H
#define DBZB3_RENDER_DATA_CONTEXT_H

#include <stdint.h>

/* Pointer word at target address 0x00470570. The render-data region is shared
 * by ATR processing and the character motion/constraint update paths. */
extern volatile uint8_t * volatile g_render_data_base;

#endif
