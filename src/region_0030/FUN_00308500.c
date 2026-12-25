#include "chooser_tcb.h"
#include "dialog_tcb.h"
#include "dialog_tables.h"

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

typedef struct {
    FileRequest *source_request;
    FileRequest *header_request;
    tcb_record *display;
    tcb_record *owner;
    tcb_record *backdrop;
} MenuResourceOwner;

struct RenderGraphSourceNode;

typedef struct {
    u8 reserved00[0x14];
    const struct RenderGraphSourceNode **roots;
} MenuResourceGraph;

typedef struct {
    MenuResourceGraph *source;
    u8 *header;
    u8 *dialog;
    u8 *transition;
    u8 reserved10[0xD];
    u8 selection;
    u8 reserved1E[0x22];
    f32 remaining;
    f32 phase;
    u8 reserved48[0x10];
    struct RenderRecordNode *node;
} MenuRenderState;

typedef struct {
    MenuRenderState *state;
    s32 countdown;
} MenuTaskWork;

extern tcb_record *register_tcb(ChooserFrame, ChooserFrame, u32, u32, u32, const char *);
extern void *memset_001258f8(void *, int, u32);
extern void FUN_0027d820(s32);
extern void FUN_002e8540(s8 *, s32, s16);
extern void FUN_002e87c0(void *, s64);
extern void FUN_002f0640(void);
extern s32 FUN_003105a0(void);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern struct RenderRecordNode *build_render_node_from_source(const struct RenderGraphSourceNode *, f32);
extern void cleanup_audio_routes(s32);
extern s32 dispatch_registered_resource_format(u8 *);
extern void initialize_scene_audio_route_zero(void);
extern void release_file_request(FileRequest *, s32);
extern void relocate_resource_graph(void *);
extern void set_render_runtime_word_00470714(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void FUN_00307d40(tcb_record *);
extern void FUN_00307cf0(tcb_record *);
extern void FUN_00308070(tcb_record *);
extern void FUN_00308450(tcb_record *);

extern const char D_0046FA10[], D_0046FA30[];
extern u32 D_00470238, D_00470708, D_0047070C;
extern u8 *D_00470704;
extern void *D_00470988;
extern s8 D_004B4B59[], D_004B4B63[];
extern s16 D_004E05F8[], D_005C4136[];
extern u8 D_005C4121[];
extern s8 D_005C4150[];
extern u8 D_005C4CB4[];

void FUN_00308500(tcb_record *task)
{
    MenuResourceOwner *resources;
    MenuTaskWork *work;
    MenuRenderState *state;
    s32 countdown;
    u8 *header;
    ChooserFrame callback;
    state = ((MenuTaskWork *)&task->rest[1])->state;
    resources = D_00470988;
    countdown = ((MenuTaskWork *)&task->rest[1])->countdown;
    work = (MenuTaskWork *)&task->rest[1];

    if (countdown != 0) {
        if (countdown == 10 && D_005C4121[0])
            cleanup_audio_routes(-1);
        work->countdown--;
        return;
    }
    if (resources->header_request->state == 3 && FUN_003105a0() == 1) {
        begin_fade_decrement_with_callbacks(-1, 0, 0);
        if (D_005C4121[0])
            initialize_scene_audio_route_zero();
        D_005C4121[0] = 1;
        state->source = resources->source_request->destination;
        resources->source_request->destination = 0;
        release_file_request(resources->source_request, 0);
        resources->source_request = 0;
        state->header = resources->header_request->destination;
        resources->header_request->destination = 0;
        release_file_request(resources->header_request, 0);
        resources->header_request = 0;
        relocate_resource_graph(state->source);
        dispatch_registered_resource_format(state->header);
        resources->display = register_tcb(FUN_00307d40, 0, 0x1001, 8, 2, D_0046FA10);
        resources->backdrop = register_tcb(FUN_00307cf0, 0, 0x3000, 8, 2, D_0046FA30);
        memset_001258f8(&resources->backdrop->rest[1], 0, 0x10);
        D_004B4B59[0] = 1;
        FUN_0027d820(0);
        if (D_004E05F8[0])
            set_render_runtime_word_00470714(1);
        else
            set_render_runtime_word_00470714(0);
        if (D_005C4122[0]) {
            header = state->header;
            D_00470704 = header;
            D_0047070C = 0x2000;
            D_00470708 = 0;
            set_resource_translation_context(header, 0x2000);
            D_00470238 = 0;
            state->node = build_render_node_from_source(state->source->roots[0], 0.0f);
            FUN_002f0640();
            FUN_002e87c0(D_005C4150, D_005C4126[0]);
            FUN_002e8540(D_005C4150, 0, D_004B4B63[0]);
            
            state->selection = (D_005C4136[0] = D_005C4CB4[0]);
            state->remaining = 60.0f;
            state->phase = 0.0f;
            if (FUN_00308070 == 0) callback = 0; else callback = FUN_00308070;
            task->frame_callback = callback;
        } else {
            u8 side_flags = 0;
            const u8 side = D_004B4B63[0] ? 4 : 2;
            side_flags |= side;
            state->dialog = FUN_0027e2d0(5, side_flags, 1, -1, 0, 0, 0, 3);
            state->transition = 0;
            header = state->header;
            D_00470704 = header;
            D_0047070C = 0x2000;
            D_00470708 = 0;
            set_resource_translation_context(header, 0x2000);
            D_00470238 = 0;
            state->node = build_render_node_from_source(state->source->roots[0], 0.0f);
            state->remaining = 60.0f;
            callback = FUN_00308450;
            state->phase = 0.0f;
            task->frame_callback = callback == 0 ? 0 : callback;
        }
    }
}
