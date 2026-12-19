#include "m2c_prelude.h"
#include "render_node_graph.h"

typedef struct FileWorkSlot FileWorkSlot;

typedef struct {
    u8 reserved_00[0x10];
    s32 graph_count;
    const RenderGraphSourceNode **graphs;
    s32 record_count;
    void **timelines;
} GraphPackage;

typedef struct {
    u32 reserved_00;
    FileWorkSlot *file;
    u32 reserved_08;
    GraphPackage *package;
    u8 reserved_10[0x10];
    RenderRecordNode **graphs;
    RenderRecordNode **records;
} GraphPackageSlot;

extern GraphPackageSlot D_005BCD20[][4];
extern char D_0046EB08[];
extern void release_file_work_reference(FileWorkSlot *);
extern void relocate_resource_graph(void *);
extern void *allocate_pool_block(u32, s32, const char *, s32);
extern void *memset_001258f8(void *, s32, u32);

void FUN_002a9930(s32 group, s32 index, void *file, s32 package_address)
{
    GraphPackageSlot *slot;
    u32 bytes;
    s32 record_index;
    s32 i;
    GraphPackage *source;
    GraphPackage *package = (GraphPackage *)(uintptr_t)(u32)package_address;
    slot = &D_005BCD20[group][index];
    if (slot->file != 0) {
        release_file_work_reference(slot->file);
        slot->file = 0;
    }
    slot->file = file;
    slot->package = package;
    if ((uintptr_t)package->graphs <= (uintptr_t)package)
        relocate_resource_graph(package);

    if (slot->package->graph_count != 0) {
        bytes = (u32)slot->package->graph_count * sizeof(RenderRecordNode *);
        slot->graphs = allocate_pool_block(bytes, 0, D_0046EB08, 0x191F);
        memset_001258f8(slot->graphs, 0, bytes);
    }
    if (slot->package->record_count != 0) {
        bytes = (u32)slot->package->record_count * sizeof(RenderRecordNode *);
        slot->records = allocate_pool_block(bytes, 0, D_0046EB08, 0x1924);
        memset_001258f8(slot->records, 0, bytes);
    }
    source = slot->package;
    for (i = 0; i < source->graph_count; ++i) {
        slot->graphs[i] = build_render_node_from_source(source->graphs[i], 0.0f);
        source = slot->package;
    }
    for (record_index = 0; record_index < source->record_count; ++record_index) {
        slot->records[record_index] = acquire_render_record_node(source->timelines[record_index], 0.0f);
        source = slot->package;
    }
}