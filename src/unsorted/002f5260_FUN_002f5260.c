#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*FrameCallback)(tcb_record *);

struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    volatile u32 priority;
    FrameCallback frame_callback;
    FrameCallback retire_callback;
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};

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

struct RenderGraphSourceNode;
struct RenderRecordNode;

typedef struct {
    u8 pad00[0x14];
    const struct RenderGraphSourceNode **roots;
    u8 pad18[4];
    s32 *tracks;
} SceneGraph;

typedef struct {
    FileRequest *graph_request, *format_request;
    SceneGraph *graph;
    u8 *format;
    tcb_record *task;
} SceneResources;

typedef struct TrackSlots {
    struct RenderRecordNode *node;
    u8 *slots[36];
    u8 pad94;
    s8 options[9];
    s16 offsets[7];
    u8 padAC[0x10];
    f32 timer;
    s16 phase;
    u16 ids[36];
} TrackSlots;

typedef struct {
    s16 settings[16];
    s16 ids[36];
} TrackDecode;

extern void release_file_request(FileRequest *, s32);
extern void relocate_resource_graph(void *);
extern s32 dispatch_registered_resource_format(u8 *);
extern void set_resource_translation_context(u8 *, s32);
extern struct RenderRecordNode *build_render_node_from_source(const struct RenderGraphSourceNode *, f32);
extern void FUN_002f4d50(void *);
extern s32 FUN_002f8340(u8 *);
extern void FUN_002f4bb0(TrackSlots *, s16);
extern void FUN_002f5120(tcb_record *);

extern u32 D_00470238, D_00470708, D_0047070C;
extern u8 *D_00470704;
extern void *D_00470970;

void FUN_002f5260(tcb_record *task)
{
    TrackSlots *state;
    SceneResources *resources;
    TrackDecode decode;
    u8 *format;
    FrameCallback next;
    s32 i;

    resources = D_00470970;
    state = (TrackSlots *)task->rest[1];
    if (resources->format == 0) {
        if (resources->format_request->state != 3) {
            goto end;
        }
        resources->graph = resources->graph_request->destination;
        resources->graph_request->destination = 0;
        release_file_request(resources->graph_request, 0);
        resources->graph_request = 0;
        resources->format = resources->format_request->destination;
        resources->format_request->destination = 0;
        release_file_request(resources->format_request, 0);
        resources->format_request = 0;
        relocate_resource_graph(resources->graph);
        dispatch_registered_resource_format(resources->format);
    }

    state->phase = 1;
    state->timer = 30.0f;
    resources = D_00470970;
    format = resources->format;
    D_00470704 = format;
    D_0047070C = 0x6000;
    D_00470708 = 0;
    set_resource_translation_context(format, 0x6000);
    D_00470238 = 0;
    state->node = build_render_node_from_source(resources->graph->roots[0], 0.0f);
    FUN_002f4d50(state);

    decode.settings[0] = state->options[0];
    decode.settings[1] = state->options[1];
    decode.settings[2] = state->options[2];
    decode.settings[3] = state->options[3];
    decode.settings[4] = state->options[4];
    decode.settings[5] = state->options[5];
    decode.settings[6] = state->options[6];
    decode.settings[7] = state->options[7];
    decode.settings[8] = state->options[8];
    decode.settings[9] = state->offsets[0];
    decode.settings[10] = state->offsets[1];
    decode.settings[11] = state->offsets[2];
    decode.settings[12] = state->offsets[3];
    decode.settings[13] = state->offsets[4];
    decode.settings[14] = state->offsets[5];
    decode.settings[15] = state->offsets[6];
    FUN_002f8340((u8 *)&decode);

    for (i = 0; i < 36; i++) {
        state->ids[i] = (u16)decode.ids[i];
    }
    for (i = 0; i < 36; i++) {
        FUN_002f4bb0(state, (s16)i);
    }

    next = FUN_002f5120;
    task->frame_callback = next == 0 ? 0 : next;
end:
    ;
}
