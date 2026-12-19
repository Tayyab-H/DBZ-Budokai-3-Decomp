#ifndef DBZ3_DESCRIPTOR_RENDER_STATE_H
#define DBZ3_DESCRIPTOR_RENDER_STATE_H

#include <stdint.h>

struct DescriptorProcessingRecord;

/* Consumers treat this as a state-record pointer, but its owner and record
 * type have not yet been established. */
extern void *volatile g_descriptor_context_pointer_00470648;
extern const float *volatile g_descriptor_render_colour_scale_0047064c;

void set_descriptor_context_pointer(void *context);
int32_t process_descriptor_runtime_draw_callback(
    struct DescriptorProcessingRecord *record);

#endif
