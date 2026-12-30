#include "m2c_prelude.h"

typedef struct RenderRecordNode RenderRecordNode;
typedef struct {
    u8 pad[0x14];
    void **models;
    u8 gap[4];
    void **timelines;
} Assets;
typedef struct {
    u16 flags;
    s16 next;
    void *resource;
    u32 bank;
    RenderRecordNode **record;
    u8 *extra;
    f32 *position;
    Assets *assets;
    f32 time;
    f32 *color;
} Settings;
typedef struct {
    u8 pad[0x30];
    Settings settings;
} SceneTask;
typedef struct {
    s8 slot;
    s8 source;
    s16 node;
    s16 model;
    s16 next;
} SceneEntry;

extern u8 D_0046BAC0[];
extern void FUN_0028e790(u8 *);
extern SceneTask *register_tcb(void *, s32, s32, s32, s32, void *);
extern void collect_render_node_graph(RenderRecordNode *, s32);
extern RenderRecordNode *build_render_node_from_source(void *, f32);
extern RenderRecordNode *acquire_render_record_node(void *, f32);

static inline void init_settings(Settings *s, s32 flags, u32 bank, RenderRecordNode **record, void *resource, f32 *position)
{
    s->flags = flags;
    s->resource = resource;
    s->bank = bank;
    s->next = -1;
    s->record = record;
    s->extra = 0;
    s->position = position;
    s->time = 1.0f;
    s->color = 0;
}

void FUN_0028ec80(SceneTask **tasks, Assets **assets, void **resources, RenderRecordNode **nodes,
                  SceneEntry *entry, s32 priority, u32 stack, u32 bank_base)
{
    s8 source_index;
    s8 slot;

    while ((slot = entry->slot) != -1) {
        SceneTask *task;
        Settings *s;
        u8 *extra;
        SceneTask **cell = &tasks[slot];
        if (*cell == 0) {
            task = register_tcb(FUN_0028e790, 0, priority + slot, 2, stack, D_0046BAC0);
            *cell = task;
        } else {
            task = *cell;
        }
        if (nodes[entry->node] != 0)
            collect_render_node_graph(nodes[entry->node], 1);
        if (entry->model & 0x8000)
            nodes[entry->node] = build_render_node_from_source(assets[entry->source]->models[entry->model & 0x7FFF], 0.0f);
        else
            nodes[entry->node] = acquire_render_record_node(assets[entry->source]->timelines[entry->model], 0.0f);
        s = &task->settings;
        extra = s->extra;
        source_index = entry->source;
        init_settings(s, s->flags, bank_base + (source_index << 16), &nodes[entry->node], resources[source_index], s->position);
        s->extra = extra;
        {
            Assets *source = assets[entry->source];
            s16 next = entry->next;
            s->assets = source;
            s->next = next;
        }
        entry++;
    }
}
