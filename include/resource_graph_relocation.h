#ifndef DBZB3_RESOURCE_GRAPH_RELOCATION_H
#define DBZB3_RESOURCE_GRAPH_RELOCATION_H

#include <stddef.h>
#include <stdint.h>

/* Partial header layout consumed by the worker at target 0x0022E0B0.
 * Field purpose beyond the observed counts and offset tables is provisional. */
typedef struct RelocatableResourceGraph {
    uint8_t unknown_00[0x10];
    int32_t tree_pointer_count;      /* +0x10 */
    uint32_t tree_pointer_table_offset; /* +0x14 */
    int32_t record_count;            /* +0x18 */
    uint32_t record_table_offset;    /* +0x1c */
    uint32_t pointer_table_20_offset; /* +0x20 */
    uint32_t pointer_table_24_offset; /* +0x24 */
} RelocatableResourceGraph;

typedef char RelocatableResourceGraph_minimum_size_is_0x28[
    (sizeof(RelocatableResourceGraph) == 0x28) ? 1 : -1];
typedef char RelocatableResourceGraph_record_count_at_0x18[
    (offsetof(RelocatableResourceGraph, record_count) == 0x18) ? 1 : -1];

/* Relocate the graph in place using the graph address as its base. */
void relocate_resource_graph(void *resource_graph);

/* Target 0x0022E630: relocate the offset tables in a separate marked blob. */
void relocate_resource_blob_pointers(void *resource_blob);

#endif
