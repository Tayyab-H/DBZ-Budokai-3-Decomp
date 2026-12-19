#include "m2c_prelude.h"

typedef struct {
    u8 reserved_00[0x1C];
    void **timelines;
} SceneTimelineOwner;

typedef struct {
    u8 reserved_000[0x24];
    SceneTimelineOwner *owner;
    u8 reserved_028[0x98];
    s32 primary_phase;
    u32 reserved_0C4;
    s32 primary_phase_time;
    u8 reserved_0CC[0x24];
    s32 first_index;
    u32 reserved_0F4;
    s32 first_frame;
    u32 reserved_0FC;
    s32 first_control;
    u8 reserved_104[0xDC];
    s32 secondary_phase;
    u32 reserved_1E4;
    s32 secondary_phase_time;
    u8 reserved_1EC[0x24];
    s32 second_index;
    u32 reserved_214;
    s32 second_frame;
} SceneMaskState;

typedef void (*TaskStep)(u8 *);
typedef struct {
    u8 reserved_00[0x1C];
    TaskStep step;
} MaskTask;

extern u8 *D_004707E0;
extern f32 D_004703BC;
extern void FUN_00269b90(void);
extern void FUN_00269cc0(void);
extern void FUN_0026cd50(u8 *);
extern u32 query_render_animation_mask(void *timeline, f32 frame);

void FUN_0026b460(u8 *task_bytes)
{
    SceneMaskState *state;
    SceneTimelineOwner *owner;
    u32 mask;
    FUN_00269b90();
    FUN_00269cc0();

    state = (SceneMaskState *)D_004707E0;
    owner = state->owner;
    mask = ~0u;
    mask &= query_render_animation_mask(owner->timelines[state->first_index],
                                        (f32)state->first_frame * D_004703BC);
    state = (SceneMaskState *)D_004707E0;
    mask &= query_render_animation_mask(owner->timelines[state->second_index],
                                        (f32)state->second_frame * D_004703BC);
    if (mask == 0xFFu) {
        MaskTask *task = (MaskTask *)task_bytes;
        state = (SceneMaskState *)D_004707E0;
        state->primary_phase = 11;
        state->primary_phase_time = 0;
        state = (SceneMaskState *)D_004707E0;
        state->secondary_phase = 18;
        state->secondary_phase_time = 0;
        state = (SceneMaskState *)D_004707E0;
        state->first_index = 47;
        state->first_control = 0;
        state->first_frame = 0;
        task->step = FUN_0026cd50 == 0 ? 0 : FUN_0026cd50;
    }
}
