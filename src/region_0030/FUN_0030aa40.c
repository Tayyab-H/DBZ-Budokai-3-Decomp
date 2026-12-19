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
    tcb_record *display;
    tcb_record *owner;
    tcb_record *backdrop;
} ArenaDialogResources;

typedef struct {
    u8 *source, *header;
    u8 *dialog[2];
    u8 *transition[2];
    u8 reserved18, transition_active[2], reserved1B;
    struct RenderRecordNode *node;
    f32 opacity, remaining;
} ArenaDialogState;

typedef struct {
    ArenaDialogState *state;
    s32 countdown;
} ArenaOwnerWork;

typedef struct { u8 reserved00[6]; u8 flags; } DialogPrefix;

extern tcb_record *register_tcb(ChooserFrame, ChooserFrame, u32, u32, u32, const char *);
extern void *memset_001258f8(void *, int, u32);
extern void FUN_0027d820(s32);
extern void FUN_0027da00(void *, f32, f32);
extern void FUN_0027dac0(void *, s8);
extern void FUN_0028df20(void);
extern s32 FUN_0028dfc0(s32, s32, s32, s32, s32, s32, s32, void *, s32);
extern void FUN_0030d150(void *, s16);
extern void FUN_0030d170(void *, s16);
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
extern u8 *D_00470704, *D_00470990;
extern const char D_0046FB00[], D_0046FB20[];
extern s8 D_004B4B59[];
extern s16 D_004E05F8[], D_005C4138[];
extern u8 D_005C4121[];
extern void FUN_00309de0(tcb_record *);
extern void FUN_00309e30(tcb_record *);
extern void FUN_0030a120(tcb_record *);
extern void FUN_0030a950(tcb_record *);

void FUN_0030aa40(tcb_record *task)
{
    ArenaDialogResources *resources;
    ArenaOwnerWork *owner;
    ArenaDialogState *state;
    s32 countdown;
    u8 *header;
    ChooserFrame callback;

    state = ((ArenaOwnerWork *)&task->rest[1])->state;
    resources = (ArenaDialogResources *)D_00470990;
    countdown = ((ArenaOwnerWork *)&task->rest[1])->countdown;
    owner = (ArenaOwnerWork *)&task->rest[1];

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
        resources->display = register_tcb(FUN_00309e30, 0, 0x1001, 8, 2, D_0046FB00);
        resources->backdrop = register_tcb(FUN_00309de0, 0, 0x3000, 8, 2, D_0046FB20);
        memset_001258f8(&resources->backdrop->rest[1], 0, 0x10);
        if (D_004E05F8[0])
            set_render_runtime_word_00470714(1);
        else
            set_render_runtime_word_00470714(0);
        D_004B4B59[0] = 3;
        FUN_0027d820(0);

        state->transition_active[0] = D_005C4122[0];
        if (state->transition_active[0] == 0) {
            state->dialog[0] = FUN_0027e2d0(5, 6, 0, -1, DIALOG_SELECTION_BYTE(D_005C4126, 0),
                                             DIALOG_SELECTION_BYTE(D_005C412A, 0), 0, 3);
            state->transition[0] = 0;
        } else {
            state->dialog[0] = 0;
            state->transition[0] = FUN_0030d480(5, 0, 0xff);
        }
        state->transition_active[1] = D_005C4122[1];
        if (state->transition_active[1] == 0) {
            state->dialog[1] = FUN_0027e2d0(5, 0xf, 0, -1, DIALOG_SELECTION_BYTE(D_005C4126, 1),
                                              DIALOG_SELECTION_BYTE(D_005C412A, 1), 0, 3);
            state->transition[1] = 0;
        } else {
            state->dialog[1] = 0;
            state->transition[1] = FUN_0030d480(5, 1, 0xff);
            FUN_0030d150(state->transition[1], 0);
        }

        header = state->header;
        D_00470704 = header;
        D_0047070C = 0x2000;
        D_00470708 = 0;
        set_resource_translation_context(header, 0x2000);
        D_00470238 = 0;
        state->node = build_render_node_from_source((*(s32 **)(state->source + 0x14))[1], 0.0f);

        if (D_005C4138[0]) {
            D_005C4138[0] = 0;
            if (state->transition_active[0]) {
                FUN_0030d150(state->transition[0], 1);
            } else {
                DialogPrefix *left = *(DialogPrefix **)(state->dialog[0] + 0x30);
                left->flags |= 8;
                FUN_0027da00(state->dialog[0], 0.5f, 1.0f);
            }
            if (state->transition_active[1] == 0) {
                DialogPrefix *right = *(DialogPrefix **)(state->dialog[1] + 0x30);
                u8 flags = right->flags;
                if (flags & 8) {
                    right->flags = flags & (u8)~8;
                    FUN_0027dac0(state->dialog[1], 4);
                }
            } else {
                FUN_0030d170(state->transition[1], 4);
                FUN_0030d150(state->transition[1], -1);
            }
            callback = FUN_0030a120;
            task->frame_callback = callback == 0 ? 0 : callback;
        } else {
            state->remaining = 20.0f;
            callback = FUN_0030a950;
            task->frame_callback = callback == 0 ? 0 : callback;
        }
    }
}
