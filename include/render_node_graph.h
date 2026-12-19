#ifndef DBZB3_RENDER_NODE_GRAPH_H
#define DBZB3_RENDER_NODE_GRAPH_H

#include <stddef.h>
#include <stdint.h>

#include "render_record_queue.h"

#define DBZ3_ADDR_RENDER_GRAPH_RECORD_QUEUE_BASE 0x004706ACu
#define DBZ3_ADDR_RENDER_GRAPH_RECORD_QUEUE_READ_INDEX 0x004706B0u
#define DBZ3_ADDR_RENDER_GRAPH_RECORD_QUEUE_INDEX 0x004706B4u
#define DBZ3_ADDR_RENDER_GRAPH_RECORD_QUEUE_CAPACITY 0x004706B8u
#define DBZ3_ADDR_RENDER_GRAPH_NODE_QUEUE_BASE 0x004706E0u
#define DBZ3_ADDR_RENDER_GRAPH_NODE_QUEUE_READ_INDEX 0x004706E4u
#define DBZ3_ADDR_RENDER_GRAPH_NODE_QUEUE_INDEX 0x004706E8u
#define DBZ3_ADDR_RENDER_GRAPH_NODE_QUEUE_CAPACITY 0x004706ECu

/* Partial source-node layout consumed by target 0x0022D860. */
typedef struct RenderGraphSourceNode {
    uint32_t unknown_00;
    uint32_t child_04_address;
    uint32_t child_08_address;
    uint32_t unknown_0c;
    uint32_t timeline_10_address;
} RenderGraphSourceNode;

typedef char RenderGraphSourceNode_size_is_0x14[
    (sizeof(RenderGraphSourceNode) == 0x14) ? 1 : -1];
typedef char RenderGraphSourceNode_child_04_at_0x04[
    (offsetof(RenderGraphSourceNode, child_04_address) == 0x04) ? 1 : -1];
typedef char RenderGraphSourceNode_child_08_at_0x08[
    (offsetof(RenderGraphSourceNode, child_08_address) == 0x08) ? 1 : -1];
typedef char RenderGraphSourceNode_timeline_10_at_0x10[
    (offsetof(RenderGraphSourceNode, timeline_10_address) == 0x10) ? 1 : -1];

RenderRecordNode *acquire_render_record_node(void *timeline, float value);
void *acquire_render_record_buffer(void *timeline, float value);
RenderRecordNode *build_render_node_from_source(
    const RenderGraphSourceNode *source, float value);
uint32_t consume_render_graph_ring_value(uint32_t queue_base_address,
                                        uint32_t read_index_address,
                                        uint32_t capacity_address);
void remove_render_queue_record(void *record);
void remove_render_queue_records_for_node_graph(RenderRecordNode *node);
void build_and_dispatch_render_records_from_source_graph(
    const RenderGraphSourceNode *source, float value,
    int32_t dispatch_after_children);
void enqueue_render_graph_record(void *record, int32_t remove_from_render_queue);
void collect_render_node_graph(RenderRecordNode *node,
                               int32_t remove_from_render_queue);

#endif
