#include "m2c_prelude.h"

typedef void (*MenuDraw)(void);
typedef struct tcb_record tcb_record;
typedef void (*MenuTaskStep)(tcb_record *);
typedef struct { u8 prefix[0x1C]; MenuTaskStep step; } AudioMenuTask;
typedef struct {
    u8 prefix[0x320];
    AudioMenuTask *task;
    u8 gap[0x24];
    MenuDraw draw_348, draw_34C, draw_350, draw_354, draw_358, draw_35C, draw_360;
    u8 gap2[0x38];
    f32 scene_clock;
    u32 reserved;
    f32 elapsed;
} AudioMenuState;

typedef struct {
    u64 prefix[2];
    u32 resource;
    u32 tail[29];
} AudioSceneResources;
typedef union { u128 align; AudioSceneResources data; } AudioSceneResourceStorage;

extern AudioMenuState *D_00470934;
extern s8 D_004703F4;
extern s16 D_004E05F8[];
extern f32 D_004E0618[];
extern const AudioSceneResourceStorage D_00456C80;
extern void set_render_runtime_word_00470714(s32);
extern void FUN_002d8d00(void);
extern void flush_render_queue_records(void);
extern void FUN_002d2e50(s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern void request_audio_resource_on_route(s32, u32, s32);
extern void FUN_002da310(void);
extern void FUN_002d9f80(void);
extern void FUN_002d9c20(void);
extern void FUN_002dfdf0(tcb_record *);

#define DRAW(field) do { MenuDraw draw = state->field; if (draw != 0) draw(); } while (0)

void FUN_002df740(void)
{
    AudioMenuState *state = D_00470934;
    f32 delta;
    set_render_runtime_word_00470714(D_004E05F8[0]);
    DRAW(draw_360);
    DRAW(draw_348);
    DRAW(draw_34C);
    DRAW(draw_350);
    DRAW(draw_354);
    DRAW(draw_35C);
    FUN_002d8d00();
    flush_render_queue_records();
    if (D_004703F4 != 3)
        delta = 1.0f;
    else
        delta = 1.2f;
    state->elapsed += delta;
    if (!(state->elapsed < 110.0f))
        FUN_002d2e50(4);
    if (!(state->elapsed < 120.0f)) {
        AudioSceneResourceStorage resources;
        resources.data = D_00456C80.data;
        set_audio_route_gain(1, D_004E0618[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, resources.data.resource | 0x20000, 0);
        state->elapsed = 0.0f;
        state->scene_clock = 95.0f;
        state->draw_348 = FUN_002da310;
        state->draw_34C = FUN_002d9f80;
        state->draw_350 = FUN_002d9c20;
        { AudioMenuTask *task = state->task; task->step = FUN_002dfdf0 == 0 ? 0 : FUN_002dfdf0; }
    }
}
