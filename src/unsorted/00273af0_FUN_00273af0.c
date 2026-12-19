#include "m2c_prelude.h"
typedef struct {
    s32 id, type, value;
    s16 timeline, route;
    u32 render_flags;
} InventoryEntry;
typedef struct {
    u8 reserved0[0x14];
    void **graphs;
    u8 reserved18[4];
    void **records;
} InventoryAssets;
typedef struct {
    u8 reserved00[0x28];
    InventoryAssets *assets;
    void *translation_a, *translation_b;
    u8 reserved34[0x290];
    s32 effect_weight;
} InventoryRenderState;
typedef struct {
    u8 reserved00[0x18];
    s16 resource_id;
    u8 reserved1A[0x1E];
    f32 scale;
} InventoryRenderBuffer;
typedef union {
    u128 q;
    s32 indices[4];
} TimelineList;
typedef struct { u128 q[2]; } InventoryColor;
typedef struct { u8 pad[0xC]; void *effect; } EffectRecord;

extern InventoryRenderState *D_00470808;
extern void *D_00470704;
extern u32 D_00470708, D_0047070C, D_00470238;
extern f32 D_004703BC;
extern const InventoryColor D_00453230;
extern const TimelineList D_00453250;
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void set_resource_translation_context(const void *, u32);
extern void apply_render_color_record(const InventoryColor *);
extern InventoryRenderBuffer *acquire_render_record_buffer(void *, f32);
extern void FUN_0026d320(InventoryRenderBuffer *, void *, s32, s32);
extern void render_record_if_active(InventoryRenderBuffer *);
extern void enqueue_render_graph_record(InventoryRenderBuffer *, s32);
extern void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
extern void apply_render_effect(void *, s32, s32, s32, f32);
extern void prepare_and_render_timeline_record(void *, f32);

#define TRANSLATE_RESOURCE(p, flags) do { \
    void *base = (p); \
    D_00470704 = base; D_0047070C = (flags); D_00470708 = 0; \
    set_resource_translation_context(base, (flags)); D_00470238 = 0; \
} while (0)

void FUN_00273af0(InventoryEntry *item, s32 use_effect)
{
    InventoryColor color;
    TimelineList timelines;
    s32 value;
    s32 high, low, mid;
    InventoryAssets *assets;
    InventoryRenderBuffer *buffer;
    push_render_state_record(0);

    value = item->value;
    low = value % 1000;
    mid = (value / 1000) % 1000;
    high = (value / 1000000) % 1000;
    if (high != 0)
        mid += 1000;
    if (mid != 0)
        low += 1000;

    assets = D_00470808->assets;
    TRANSLATE_RESOURCE(D_00470808->translation_b, 0x11401280);
    push_render_state_record(0);
    if (item->render_flags & 1) {
        color = D_00453230;
        apply_render_color_record(&color);
    }
    buffer = acquire_render_record_buffer(assets->records[78], 0.0f);
    buffer->resource_id = (s16)item->id;
    FUN_0026d320(buffer, D_00470808->translation_b, buffer->resource_id, 9);
    buffer->scale *= 0.8f;
    render_record_if_active(buffer);
    enqueue_render_graph_record(buffer, 1);

    TRANSLATE_RESOURCE(D_00470808->translation_a, 0x11401200);
    build_and_dispatch_render_records_from_source_graph(assets->graphs[4], 1, (f32)low);
    build_and_dispatch_render_records_from_source_graph(assets->graphs[5], 1, (f32)mid);
    build_and_dispatch_render_records_from_source_graph(assets->graphs[6], 1, (f32)high);
    timelines = D_00453250;
    push_render_state_record(0);
    if (use_effect) {
        const EffectRecord *r = assets->records[12];
        apply_render_effect(r->effect, 0, 0, 0, (f32)D_00470808->effect_weight * D_004703BC);
    }
    if (item->id == 0x242)
        build_and_dispatch_render_records_from_source_graph(assets->graphs[2], 1, 0.0f);
    else
        prepare_and_render_timeline_record(assets->records[timelines.indices[item->timeline]], 0.0f);
    pop_render_state_record();
    pop_render_state_record();
    if (item->render_flags & 2)
        prepare_and_render_timeline_record(assets->records[41], 0.0f);
    if (item->render_flags & 4)
        prepare_and_render_timeline_record(assets->records[42], 0.0f);
    pop_render_state_record();
}
