
#include "m2c_prelude.h"
extern s32 request_character_render_slot_resource(u8 *, s32);
extern void refresh_character_slot_resource_state(void *, s32);
extern void select_character_animation_variant(void *, int);
extern int count_character_animation_selector_matches(int, int);
extern void FUN_00226030(int, const void *);
extern void FUN_00243de0(int, const void *);
extern void FUN_001d5b30(void *);
extern s32 FUN_0021c660(s32);
extern void FUN_001e9b00(u32, int, u32, void *, float, float);
extern void FUN_00246eb0(void *);
typedef struct { u32 context; int active; int selection; int pad; } __attribute__((aligned(16))) SelectionEvent;
typedef struct { u8 pad[16]; u32 context; u8 pad2[4]; u16 slot; u8 pad3[22]; } __attribute__((aligned(16))) SelectionPayload;
typedef struct { u32 context; int active; u32 reserved; } TimerEvent;
void process_character_animation_mode_0x2a(void *character)
{
    u8 *state = character;
    u8 *context;
    float timer;
    int old_bucket;
    int new_bucket;
    if (*(int *)(state+0x1cfc) != 0x2a)
        return;
    request_character_render_slot_resource(state, 1);
    refresh_character_slot_resource_state(character, 1);
    if (*(int *)(state+0x1dbc) != 0) {
        SelectionEvent event;
        SelectionPayload payload;
        float selection;
        select_character_animation_variant(state+0x650, 1);
        event.context = *(u32 *)(state+0x1350);
        event.active = 1;
        if (**(s16 **)(state+0xbb0) != 0 &&
            count_character_animation_selector_matches(0, 0x1b) > 0) {
            selection = 0.0f;
        } else {
            s8 *records = *(s8 **)(state+0x1cf8);
            int record = *(int *)(state+0xba4);
            selection = (float)(records[record * 20 + 0xdd] * 1000);
        }
        event.selection = (int)selection;
        FUN_00226030(8, &event);
        payload.context = *(u32 *)(state+0x1350);
        payload.slot = *(u32 *)(state+0xba4);
        FUN_00243de0(1, &payload);
    }
    {
    TimerEvent started;
    *(int *)(state+0x1a4c) = 1;
    *(float *)(state+0x1a50) = 600.0f;
    started.context = *(u32 *)(state+0x1350);
    started.active = 1;
    FUN_00226030(0x33, &started);
    }
    FUN_001d5b30(character);
    {
    float no_step = 0.0f;
    *(float *)(state+0x1a54) = *(float *)(state+0x1a50);
    timer = *(float *)(state+0x1a50) - no_step;
    *(float *)(state+0x1a50) = timer;
    timer = (timer > no_step) ? timer : no_step;
    *(float *)(state+0x1a50) = timer;
    }
    context = (u8 *)FUN_0021c660(*(s32 *)(state+0x1350));
    *(float *)(context+0xf4) = *(float *)(state+0x1a50);
    old_bucket = (int)*(float *)(state+0x1a54) / 60;
    new_bucket = (int)*(float *)(state+0x1a50) / 60;
    if (old_bucket > new_bucket)
        FUN_001e9b00(*(u32 *)(state+0x1350)+2u, 0x34, 0, 0, 0.0f, 1.0f);
    FUN_00246eb0(character);
}
