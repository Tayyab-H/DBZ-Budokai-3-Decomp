#include "m2c_prelude.h"
#include <stddef.h>
#include "audio_routes.h"
#include "format_dispatch_registry.h"
#include "render_node_graph.h"
#include "resource_graph_relocation.h"
#include "resource_translation_context.h"

typedef struct FileRequest {
    s8 kind, owns_buffer;
    u8 pad02[2];
    s16 state;
    char path[0x3A];
    s32 work_option;
    u8 pad44[0x10];
    void *destination;
    struct FileRequest *newer, *older;
    u32 reserved60;
} FileRequest;

typedef struct SceneWaitPair {
    FileRequest *first;
    FileRequest *last;
    void *task;
} SceneWaitPair;

typedef struct SceneWaitGraph {
    u8 reserved_00[0x14];
    const RenderGraphSourceNode **sources;
    u8 reserved_18[4];
    void **timelines;
} SceneWaitGraph;

typedef struct SceneWaitContext {
    SceneWaitGraph *graph;
    void *translation_resource;
    RenderRecordNode *nodes[4];
    u8 reserved_18[0x14];
    RenderRecordNode *node_2c;
    u8 reserved_30[7];
    u8 active_mode;
    u8 reserved_38[4];
    f32 remaining_time;
    u8 reserved_40[4];
    u8 audio_route_initialized;
    u8 reserved_45[3];
} SceneWaitContext;

typedef struct SceneWaitTail {
    SceneWaitContext *context;
    s32 countdown;
} SceneWaitTail;

typedef struct SceneWaitTask {
    u8 reserved_00[0x1c];
    void (*step)(u8 *);
    u8 reserved_20[0x10];
    SceneWaitTail state;
} SceneWaitTask;

typedef char file_req_size_check[(sizeof(FileRequest) == 0x64) ? 1 : -1];
typedef char file_req_dest_check[(offsetof(FileRequest,destination) == 0x54) ? 1 : -1];
typedef char waiter_pair_size_check[(sizeof(SceneWaitPair) == 0xc) ? 1 : -1];
typedef char waiter_context_size_check[(sizeof(SceneWaitContext) == 0x48) ? 1 : -1];
typedef char waiter_task_state_check[(offsetof(SceneWaitTask,state) == 0x30) ? 1 : -1];

extern SceneWaitPair *D_0047092C;
extern f32 D_004E0610[];
extern s16 D_004E05F8[];
extern void *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
void begin_fade_decrement_with_callbacks(s32 mode, s32 complete, s32 per_frame);
void release_file_request(FileRequest *request, s32 option);
void set_render_runtime_word_00470714(s32 value);
void tick_scene_effect_variant_transition_context(u8 *task);

void tick_scene_effect_resource_wait_context(void *wrapper)
{
    SceneWaitTask *task = wrapper;
    SceneWaitPair *pair = D_0047092C;
    SceneWaitTail *state = &task->state;
    SceneWaitContext *context = task->state.context;
    s32 countdown = task->state.countdown;

    if (countdown != 0) {
        if (countdown == 10) {
            cleanup_audio_routes(-1);
        }
        state->countdown--;
        return;
    }
    if (pair->last->state != 3) {
        return;
    }
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    set_audio_route_gain(D_004E0610[0], 0);
    request_audio_resource_on_route(0, 0x210a8, 0);
    set_audio_route_state(0, 0);
    context->graph = pair->first->destination;
    pair->first->destination = 0;
    release_file_request(pair->first, 0);
    context->translation_resource = pair->last->destination;
    pair->last->destination = 0;
    release_file_request(pair->last, 0);
    relocate_resource_graph(context->graph);
    dispatch_registered_resource_format(context->translation_resource);
    if (D_004E05F8[0] != 0) {
        set_render_runtime_word_00470714(1);
    } else {
        set_render_runtime_word_00470714(0);
    }
    {
    void *translation = context->translation_resource;
    D_00470704 = translation;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(translation, 0x1000);
    }
    D_00470238 = 0;
    context->nodes[0] = build_render_node_from_source(context->graph->sources[0], 0.0f);
    context->nodes[1] = acquire_render_record_node(context->graph->timelines[11], 0.0f);
    context->nodes[2] = acquire_render_record_node(context->graph->timelines[10], 0.0f);
    context->nodes[3] = build_render_node_from_source(context->graph->sources[2], 0.0f);
    context->node_2c = build_render_node_from_source(context->graph->sources[4], 0.0f);
    context->remaining_time = 35.0f;
    context->active_mode = 1;
    context->audio_route_initialized = 0;
    task->step = tick_scene_effect_variant_transition_context == 0 ? (void (*)(u8 *))0 : tick_scene_effect_variant_transition_context;
}
