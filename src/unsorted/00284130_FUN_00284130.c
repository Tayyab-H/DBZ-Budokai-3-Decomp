#include "m2c_prelude.h"
typedef struct {
    u8 pad[0x14];
    void **models;
    void *unknown;
    void **tracks;
} TimerGraph;
typedef struct {
    s32 track;
    s32 unused;
    s32 frame;
} TimerTimeline;
typedef struct {
    s32 mode;
    s32 phase;
    s32 variant;
    s32 tick;
    u8 reserved10[0x20];
    TimerGraph *graph;
    u8 *translation;
    u8 reserved38[0x10];
    TimerTimeline face;
    u8 reserved54[0x24];
    TimerTimeline detail;
} TimerState;
typedef struct { float x, y, z, w; } RenderVector;
typedef struct { u128 a, b; } DefaultPair;
typedef struct { RenderVector d, e; } DefaultTail;
typedef struct { RenderVector a; DefaultPair pair; DefaultTail tail; } DefaultStateRecord;
typedef struct { u128 b, c; } PushPair;
typedef struct { RenderVector a; PushPair pair; RenderVector d, e; } PushStateRecord;
extern TimerState *D_00470824;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern f32 D_004703BC;
void set_resource_translation_context(u8 *, s32);
void queue_zbuf_register_update(u32, u32);
void push_render_state_record(const PushStateRecord *);
void load_default_render_state_record(DefaultStateRecord *);
s32 acquire_render_record_buffer(s32, f32);
void apply_render_position_vector(const f32 *);
void render_record_if_active(void *);
void prepare_and_render_timeline_record(void *, f32);
void pop_render_state_record(void);
void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
void enqueue_render_graph_record(s32, s32);

void FUN_00284130(void)
{
    TimerState *state = D_00470824;
    TimerGraph *graph;
    TimerTimeline *detail;
    s32 buffer;
    s32 high, mid, low, mode;
    void *translation;
    if (state->phase < 3)
        return;
    mode = state->mode;
    translation = state->translation;
    D_00470704 = translation;
    D_0047070C = mode;
    D_00470708 = 0;
    set_resource_translation_context(translation, mode);
    D_00470238 = 0;
    queue_zbuf_register_update(0, 1);
    graph = D_00470824->graph;
    push_render_state_record(0);
    load_default_render_state_record(0);
    state = D_00470824;
    buffer = acquire_render_record_buffer((s32)graph->tracks[state->face.track],
                (f32)state->face.frame * D_004703BC);
    apply_render_position_vector((const f32 *)((u8 *)buffer + 0x20));
    push_render_state_record(0);
    load_default_render_state_record(0);
    render_record_if_active((void *)buffer);
    detail = &D_00470824->detail;
    prepare_and_render_timeline_record(graph->tracks[detail->track], (f32)detail->frame * D_004703BC);
    pop_render_state_record();
    if (D_00470824->variant == 2)
        build_and_dispatch_render_records_from_source_graph(graph->models[3], 1,
                    (f32)detail->frame * D_004703BC);
    state = D_00470824;
    low = state->tick % 1000;
    mid = (state->tick / 1000) % 1000;
    high = (state->tick / 1000000) % 1000;
    if (high)
        mid += 1000;
    if (mid)
        low += 1000;
    build_and_dispatch_render_records_from_source_graph(graph->models[0], 1, (f32)low);
    build_and_dispatch_render_records_from_source_graph(graph->models[1], 1, (f32)mid);
    build_and_dispatch_render_records_from_source_graph(graph->models[2], 1, (f32)high);
    enqueue_render_graph_record(buffer, 1);
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
}
