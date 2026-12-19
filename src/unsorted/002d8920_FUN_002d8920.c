#include "m2c_prelude.h"
typedef void (*SceneFn)(void);
typedef struct {
    u8 a[0x344]; SceneFn active; u8 b[0x24]; SceneFn next;
    u8 c[8]; s32 mode; u8 d[0xc]; f32 elapsed;
} SceneState;
typedef struct { unsigned __int128 a,b; } RecordPair;
typedef union {
    struct { RecordPair pair[4]; u64 tail; } records;
    u32 audio_id[34];
    struct { u64 words[17]; } payload;
} SoundBank;
extern SceneState *D_00470934;
extern s8 D_004703F4;
extern const SoundBank D_00456C80;
extern f32 D_004E0618[];
extern void FUN_002d8890(void),FUN_002db600(void);
extern void set_audio_route_gain(f32,s32);
extern void set_audio_route_state(s32,s32);
extern void request_audio_resource_on_route(s32,u32,s32);
void FUN_002d8920(void)
{
    SceneState *state=D_00470934;
    s32 slot;
    f32 elapsed,delta;
    FUN_002d8890();
    if (D_004703F4!=3) delta=1.0f;
    else delta=1.2f;
    elapsed=(state->elapsed+=delta);
    if (elapsed<=30.0f) return;
    state->elapsed=0;
    switch(state->mode) {
    case 0: slot=2; break;
    case 1: slot=3; break;
    case 2: slot=4; break;
    case 3: slot=5; break;
    case 4: slot=7; break;
    case 5: slot=9; break;
    default: slot=9; break;
    }
    if (state->active!=FUN_002db600) {
        SoundBank bank;
        bank.payload=D_00456C80.payload;
        if ((s8)slot!=-1) {
            set_audio_route_gain(D_004E0618[0],1);
            set_audio_route_state(1,0);
            request_audio_resource_on_route(1,bank.audio_id[(s8)slot]|0x20000u,0);
        }
    }
    state->next=FUN_002d8890;
}