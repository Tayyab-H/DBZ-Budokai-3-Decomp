#ifndef DBZB3_TRANSFORM_RESOURCE_LIST_H
#define DBZB3_TRANSFORM_RESOURCE_LIST_H

#include <stddef.h>
#include <stdint.h>

#include "transform_bounds.h"

typedef struct TransformResourceList {
    int32_t entry_count;             /* +0x00 */
    uint32_t entry_offset_table;     /* +0x04, relative to list base */
} TransformResourceList;

typedef struct TransformResourceListItem {
    uint32_t flags;                  /* +0x00 */
    uint8_t unknown_04[0x0c];
    float position_and_radius[4];    /* +0x10; W is passed as the radius */
} TransformResourceListItem;

typedef int64_t (*TransformResourceListCallback)(
    TransformResourceListItem *item);

typedef char TransformResourceList_header_size_is_8[
    (sizeof(TransformResourceList) == 8) ? 1 : -1];
typedef char TransformResourceListItem_vector_at_0x10[
    (offsetof(TransformResourceListItem, position_and_radius) == 0x10) ? 1 : -1];

/* Target 0x00138380; default callback used when the global callback is null. */
int64_t default_transform_resource_list_callback(
    TransformResourceListItem *item);

/* Target 0x00138070; returns the first generated resource/DMA address. */
uint64_t process_transform_resource_list(
    TransformResourceList *resource_list,
    uint32_t **dma_cursor);

#endif
