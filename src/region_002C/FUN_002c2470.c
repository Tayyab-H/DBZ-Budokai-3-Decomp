#include "m2c_prelude.h"
#include "tcb_scheduler.h"
#include <stddef.h>

/* Same prefix/field types as the selected 0022C060 implementation. */
typedef struct AnimationContext {
    u8 pad[0x10];
    void *secondary;
} AnimationContext;

typedef struct {
    AnimationContext *context;
    u32 flags;
    s32 mask;
    u32 modes;
    f32 frame;
} RenderRecordNode;

typedef struct {
    u8 reserved00[4];
    u8 *renderHeader;
    RenderRecordNode *node;
    u8 reserved0C[0xAF - 0x0C];
    u8 phase;
    u8 reservedB0[0xC4 - 0xB0];
    f32 timeRemaining;
    u8 reservedC8[0xD0 - 0xC8];
} SceneTransition;

typedef char TransitionSizeCheck[sizeof(SceneTransition) == 0xD0 ? 1 : -1];
typedef char TransitionTimerOffsetCheck[offsetof(SceneTransition, timeRemaining) == 0xC4 ? 1 : -1];

extern s32 D_00470238;
extern f32 D_004703BC;
extern u8 *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void flush_render_queue_records(void);
extern void FUN_00133b50(const f32 *fourCoordinates, s32 mode);
extern void FUN_002c0860(SceneTransition *);
extern void FUN_002c1f90(tcb_record *);

typedef void (*TaskCallback)(tcb_record *);

void FUN_002c2470(tcb_record *record)
{
    u8 *task = (u8 *)record;
    TaskCallback callback;
    SceneTransition *state = (SceneTransition *)(*(u32 *)(task + 0x30));
    RenderRecordNode *node;
    u8 *header;
    f32 remaining;

    /* Both context resets and the load between calls are present in retail. */
    header = state->renderHeader;
    D_00470704 = header;
    D_0047070C = 0x2000;
    D_00470708 = 0;
    set_resource_translation_context(header, 0x2000);
    D_00470238 = 0;

    header = state->renderHeader;
    D_00470704 = header;
    D_0047070C = 0x2000;
    D_00470708 = 0;
    set_resource_translation_context(header, 0x2000);
    D_00470238 = 0;

    node = state->node;
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
    }
    FUN_002c0860(state);
    flush_render_queue_records();
    FUN_00133b50(0, 0);

    remaining = state->timeRemaining - D_004703BC;
    state->timeRemaining = remaining;
    if (remaining <= 0.0f) {
        state->phase = 0xB;
        if (&FUN_002c1f90 == 0)
            callback = 0;
        else
            callback = &FUN_002c1f90;
        *(s32 *)(task + 0x1C) = (s32)callback;
    }
}
