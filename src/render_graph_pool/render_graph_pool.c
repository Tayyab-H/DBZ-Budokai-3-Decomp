#include "render_graph_pool.h"

#include "render_node_graph.h"
#include "render_runtime_controls.h"
#include "render_state_stack.h"

#include <string.h>

extern void *allocate_pool_block(uint32_t byte_count, int allocation_class,
                                 const char *source_file, uint32_t line);

#define DBZ3_RENDER_GRAPH_ALLOC_SOURCE ((const char *)(uintptr_t)0x0046A6D8u)

extern volatile uint32_t *render_graph_global_word(uint32_t address);


extern void initialize_render_graph_index_ring(uint32_t pool_address,
                                               uint32_t index_array_address,
                                               int32_t capacity,
                                               uint32_t element_size);


void *initialize_render_graph_pool_contents(void);


void allocate_render_graph_pools(int32_t record_capacity,
                                 int32_t sort_queue_capacity,
                                 int32_t state_capacity,
                                 int32_t node_capacity);


void process_render_active_list_entry(RenderActiveListEntry *entry);


void process_render_active_list_flagged_0x100(void);


void mark_render_active_entry(RenderActiveListEntry *entry,
                              uint32_t request_prepare)
{
    entry->flags_0c |= 0x100u;
    if (request_prepare != 0u) {
        remove_render_queue_records_for_node_graph(
            (RenderRecordNode *)(uintptr_t)entry->render_node_18_address);
    }
}

void mark_render_active_entries_by_state_mask(uint32_t entry_mask,
                                              uint32_t state_mask,
                                              int32_t selection_mode,
                                              uint32_t request_prepare);


RenderActiveListEntry *enqueue_render_graph_source_by_key(
    const RenderGraphSourceNode *source, uint32_t argument_04,
    uint32_t argument_08, uint32_t sort_key);

