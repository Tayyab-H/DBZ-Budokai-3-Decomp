#ifndef DBZ3_RENDER_CONTEXT_SLOT_H
#define DBZ3_RENDER_CONTEXT_SLOT_H

#include <stdint.h>

/* Pointer slots are initialized at runtime; overrides support a linked layout. */
#ifndef DBZ3_ADDR_RENDER_CONTEXT_VECTOR_MATRIX_PTR
#define DBZ3_ADDR_RENDER_CONTEXT_VECTOR_MATRIX_PTR 0x0045f500u
#endif
#ifndef DBZ3_ADDR_RENDER_CONTEXT_ROW_MATRIX_PTR
#define DBZ3_ADDR_RENDER_CONTEXT_ROW_MATRIX_PTR 0x0045f504u
#endif
#ifndef DBZ3_ADDR_RENDER_CONTEXT_ACTIVE_FLAGS_PTR
#define DBZ3_ADDR_RENDER_CONTEXT_ACTIVE_FLAGS_PTR 0x0045f508u
#endif
#ifndef DBZ3_ADDR_RENDER_CONTEXT_OUTPUT_COLUMN_PTR
#define DBZ3_ADDR_RENDER_CONTEXT_OUTPUT_COLUMN_PTR 0x0045f50cu
#endif
#ifndef DBZ3_ADDR_RENDER_CONTEXT_OUTPUT_ROW_PTR
#define DBZ3_ADDR_RENDER_CONTEXT_OUTPUT_ROW_PTR 0x0045f510u
#endif
#ifndef DBZ3_ADDR_RENDER_CONTEXT_MODE
#define DBZ3_ADDR_RENDER_CONTEXT_MODE 0x00470268u
#endif

/* A negative active_state leaves the slot's stored flag unchanged. */
void update_render_context_slot(int32_t slot_index, int32_t active_state,
                                const void *vector_column,
                                const void *row_vector);

#endif
