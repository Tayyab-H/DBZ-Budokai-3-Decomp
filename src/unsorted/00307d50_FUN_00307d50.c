#include "chooser_tcb.h"

extern void *D_00470988;
extern f32 D_004703BC;
extern u8 D_004B4B56[];
void FUN_003077e0(void *);
void FUN_002e6960(u8);
void dispatch_scene_runtime_mode(void);
void FUN_002f03e0(void);

typedef struct {
    u8 prefix[0x44];
    f32 opacity;
    u8 rest[0x44];
} MenuState;

typedef struct {
    u8 prefix[0x30];
    f32 red, green, blue, alpha;
} FadeTask;
typedef struct {
    u8 prefix[0x10];
    FadeTask *fade;
} SceneResources;

void FUN_00307d50(tcb_record *task)
{
    SceneResources *resources;
    MenuState *state;
    FadeTask *fade;
    f32 opacity;

    state = (MenuState *)task->rest[1];
    resources = D_00470988;
    opacity = state->opacity;
    if (opacity < 1.0f)
        state->opacity = opacity + 0.05f * D_004703BC;
    if (!(state->opacity <= 1.0f))
        state->opacity = 1.0f;
    if (state->opacity < 1.0f) {
        FUN_003077e0(state);
        opacity = state->opacity;
        fade = resources->fade;
        fade->red = 0.0f;
        fade->green = 0.0f;
        fade->blue = 0.0f;
        fade->alpha = opacity;
    } else {
        FUN_002e6960(D_004B4B56[0]);
        dispatch_scene_runtime_mode();
        FUN_002f03e0();
    }
}
