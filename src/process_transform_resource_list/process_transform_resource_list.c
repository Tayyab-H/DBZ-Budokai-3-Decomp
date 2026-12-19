#include "transform_resource_list.h"

#include "depth_render_record.h"
#include "render_packet_record.h"
#include "render_state_helpers.h"
#include "render_resource_packet_builder.h"
#include "vu_matrix_state.h"

#define TRANSFORM_RESOURCE_LIST_CALLBACK_SLOT 0x0047cac0u
#define TRANSFORM_RESOURCE_LIST_MATRIX_SAVE   0x00459210u
#define TRANSFORM_RESOURCE_LIST_MATRIX_BASE   0x00459390u
#define TRANSFORM_RESOURCE_LIST_MODE_WORD     0x00470254u

int64_t default_transform_resource_list_callback(
    TransformResourceListItem *item)
{
    (void)item;
    return 0;
}

uint64_t process_transform_resource_list(
    TransformResourceList *resource_list,
    uint32_t **dma_cursor);

