#ifndef DBZ3_RENDER_RESOURCE_PACKET_BUILDER_H
#define DBZ3_RENDER_RESOURCE_PACKET_BUILDER_H

#include <stdint.h>

struct TransformResourceListItem;

/*
 * Behavior model for 0x00138390. The target also consumes its incoming $s8
 * register; callers pass that value explicitly here so the behavior model
 * records both observed call paths without inventing one shared meaning.
 */
uint32_t build_transform_resource_packets(
    const struct TransformResourceListItem *item,
    uint32_t state_mask,
    uint32_t complement_mask,
    uint32_t inherited_s8_value);

#endif
