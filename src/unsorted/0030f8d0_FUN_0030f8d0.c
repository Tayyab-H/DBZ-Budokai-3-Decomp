#include "m2c_prelude.h"

typedef struct RenderRecordNode RenderRecordNode;

typedef struct {
    RenderRecordNode *nodes[2];
    u8 reserved08[8];
    f32 elapsed;
} TransitionRenderState;

typedef struct {
    u8 reserved00[0xC];
    u8 *header;
} TransitionResources;

extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047099C;

extern void flush_render_queue_records(void);
extern void FUN_00133b50(s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void FUN_0030f270(u8 *);
extern void FUN_0030f790(u8 *);

typedef void (*RenderCallback)(u8 *);

void FUN_0030f8d0(u8 *task)
{
    TransitionRenderState *state = *(TransitionRenderState **)(task + 0x30);
    TransitionResources *resources = (TransitionResources *)D_0047099C;
    RenderCallback callback;
    u8 *header;
    f32 elapsed;

    flush_render_queue_records();
    FUN_00133b50(0, 0);
    header = resources->header;
    D_00470704 = (s32)header;
    D_0047070C = 0x6000;
    D_00470708 = 0;
    set_resource_translation_context(header, 0x6000);
    D_00470238 = 0;
    if (state->nodes[0]) {
        advance_render_animation_node(state->nodes[0], 1.0f);
        collect_render_queue_records((u8 *)state->nodes[0]);
    }
    if (state->nodes[1]) {
        advance_render_animation_node(state->nodes[1], 1.0f);
        collect_render_queue_records((u8 *)state->nodes[1]);
    }
    elapsed = state->elapsed - D_004703BC;
    state->elapsed = elapsed;
    if (elapsed <= 0.0f) {
        FUN_0030f270((u8 *)state);
        callback = FUN_0030f790;
        *(RenderCallback *)(task + 0x1C) = callback == 0 ? 0 : callback;
    }
}
