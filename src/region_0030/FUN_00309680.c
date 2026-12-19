#include "chooser_tcb.h"
#include "dialog_tcb.h"
#include "dialog_tables.h"

typedef struct {
    u8 reserved00[4];
    s16 state;
    u8 reserved06[0x4E];
    u8 *buffer;
} FileRequestSlot;

typedef struct {
    FileRequestSlot *source_request;
    FileRequestSlot *header_request;
    tcb_record *owner;
    tcb_record *display;
    tcb_record *backdrop;
} DialogResources;

typedef struct {
    u8 *source;
    u8 *header;
    tcb_record *left;
    tcb_record *right;
    u32 reserved10;
    struct RenderRecordNode *node;
    f32 remaining;
    f32 opacity;
} DialogRenderState;

typedef struct {
    DialogRenderState *state;
    s32 countdown;
} DialogOwnerWork;

typedef struct {
    u8 *dialog;
    u8 *transition;
    DialogRenderState *scene;
    u8 reserved0c;
    u8 side;
    u8 request;
    u8 selector;
    u8 variant;
    u8 initial_frame;
    u8 layout;
    u8 reserved13;
} DialogChildWork;

extern tcb_record *register_tcb(ChooserFrame, ChooserFrame, u32, u32, u32, const char *);
extern void *memset_001258f8(void *, int, u32);
extern void FUN_0027d820(s32);
extern void FUN_0028df20(void);
extern s32 FUN_0028dfc0(s32, s32, s32, s32, s32, s32, s32, void *, s32);
extern u8 *FUN_0030d480(u8, u8, u8);
extern s32 FUN_003105a0(void);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern struct RenderRecordNode *build_render_node_from_source(s32, f32);
extern void cleanup_audio_routes(s32);
extern s32 dispatch_registered_resource_format(u8 *);
extern void initialize_scene_audio_route_zero(void);
extern void release_file_request(void *, s32);
extern void relocate_resource_graph(void *);
extern void set_render_runtime_word_00470714(s32);
extern void set_resource_translation_context(u8 *, s32);
extern u32 D_00470238, D_00470708, D_0047070C;
extern u8 *D_00470704;
extern u8 *D_0047098C;
extern const char D_0046FA88[], D_0046FA98[], D_0046FAB0[];
extern s8 D_004B4B59[];
extern s16 D_004E05F8[];
extern u8 D_005C4121[];
extern void FUN_00308ae0(tcb_record *);
extern void FUN_00308a90(tcb_record *);
extern void FUN_00308d50(tcb_record *);
extern void FUN_00309000(tcb_record *);
extern void FUN_003095a0(tcb_record *);

/* Transfer the loaded scene resources and install the frame callbacks. */
void FUN_00309680(tcb_record *task)
{
    DialogRenderState *state = ((DialogOwnerWork *)&task->rest[1])->state;
    DialogResources *resources = (DialogResources *)D_0047098C;
    s32 countdown = ((DialogOwnerWork *)&task->rest[1])->countdown;
    DialogOwnerWork *owner = (DialogOwnerWork *)&task->rest[1];
    DialogChildWork *child;
    tcb_record *left;
    tcb_record *right;
    u8 *header;
    ChooserFrame callback;

    if (countdown != 0) {
        if (countdown == 10 && D_005C4121[0])
            cleanup_audio_routes(-1);
        owner->countdown--;
        return;
    }
    if (resources->header_request->state == 3 && FUN_003105a0() == 1) {
        begin_fade_decrement_with_callbacks(-1, 0, 0);
        if (D_005C4121[0])
            initialize_scene_audio_route_zero();
        D_005C4121[0] = 1;
        state->source = resources->source_request->buffer;
        resources->source_request->buffer = 0;
        release_file_request(resources->source_request, 0);
        resources->source_request = 0;
        state->header = resources->header_request->buffer;
        resources->header_request->buffer = 0;
        release_file_request(resources->header_request, 0);
        resources->header_request = 0;
        relocate_resource_graph(state->source);
        dispatch_registered_resource_format(state->header);
        FUN_0028df20();
        FUN_0028dfc0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
        resources->display = register_tcb(FUN_00308ae0, 0, 0x1001, 8, 2, D_0046FA88);
        resources->backdrop = register_tcb(FUN_00308a90, 0, 0x3000, 8, 2, D_0046FA98);
        memset_001258f8(&resources->backdrop->rest[1], 0, 0x10);
        if (D_004E05F8[0])
            set_render_runtime_word_00470714(1);
        else
            set_render_runtime_word_00470714(0);
        D_004B4B59[0] = 0;
        FUN_0027d820(0);

        state->left = (left = register_tcb(0, 0, 0x2100, 8, 2, D_0046FAB0));
        child = (DialogChildWork *)&left->rest[1];
        memset_001258f8(child, 0, sizeof(*child));
        child->side = 0;
        if (D_005C4122[0] == 0) {
            child->dialog = FUN_0027e2d0(5, 2, 1, -1,
                DIALOG_SELECTION_BYTE(D_005C4126, child->side),
                DIALOG_SELECTION_BYTE(D_005C412A, child->side), 0, 3);
            child->transition = 0;
            callback = FUN_00309000;
            left->frame_callback = callback == 0 ? 0 : callback;
        } else {
            child->dialog = 0;
            child->transition = FUN_0030d480(1, 0, 0);
            callback = FUN_00308d50;
            left->frame_callback = callback == 0 ? 0 : callback;
        }
        child->scene = state;
        child->selector = 2;
        child->variant = 1;
        child->initial_frame = 0;
        child->layout = 1;

        {
        DialogChildWork *right_work;
        state->right = (right = register_tcb(0, 0, 0x2100, 8, 2, D_0046FAB0));
        right_work = (DialogChildWork *)&right->rest[1];
        memset_001258f8(right_work, 0, sizeof(*right_work));
        right_work->side = 1;
        if (D_005C4122[1] == 0) {
            right_work->dialog = FUN_0027e2d0(5, 5, 2, -1,
                DIALOG_SELECTION_BYTE(D_005C4126, right_work->side),
                DIALOG_SELECTION_BYTE(D_005C412A, right_work->side), 0, 3);
            right_work->transition = 0;
            callback = FUN_00309000;
            right->frame_callback = callback == 0 ? 0 : callback;
        } else {
            right_work->dialog = 0;
            right_work->transition = FUN_0030d480(4, 1, 1);
            callback = FUN_00308d50;
            right->frame_callback = callback == 0 ? 0 : callback;
        }
        right_work->scene = state;
        right_work->selector = 5;
        right_work->variant = 2;
        right_work->initial_frame = 1;
        right_work->layout = 4;

        }

        header = state->header;
        D_00470704 = header;
        D_0047070C = 0x2000;
        D_00470708 = 0;
        set_resource_translation_context(header, 0x2000);
        D_00470238 = 0;
        state->node = build_render_node_from_source((*(s32 **)(state->source + 0x14))[1], 0.0f);
        state->remaining = 20.0f;
        callback = FUN_003095a0;
        task->frame_callback = callback == 0 ? 0 : callback;
    }
}
