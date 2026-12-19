#include "m2c_prelude.h"

typedef struct CallbackTask CallbackTask;
typedef struct {
    s8 selector;
    s8 flags[7];
    s32 time;
} SceneSelection;
typedef struct {
    u8 pad00[8];
    void *dialog;
    u8 pad0c[0x45];
    u8 reload;
    u8 pad52[6];
    s8 flags[7];
    u8 selector;
    s32 time;
    s32 remaining;
} SceneState;
typedef void (*SceneTick)(CallbackTask *);
struct CallbackTask {
    u8 pad00[0x1c];
    SceneTick tick;
    u8 pad20[0x10];
    SceneState *state;
};

extern s64 FUN_001f04c0(s32);
extern void FUN_001f0810(s32, s32);
extern void FUN_001f0830(s32, s32);
extern s8 FUN_0027daa0(void *);
extern s8 FUN_0027dab0(void *);
extern s16 FUN_0027dae0(void *);
extern s32 FUN_0027daf0(void *, SceneSelection *);
extern void FUN_0027db20(void *);
extern void FUN_00299240(s32);
extern void FUN_002a8ce0(s32, u8 *);
extern void FUN_002b5fd0(u64, u8);
extern void FUN_002ebbd0(SceneState *);
extern void D_002EBFA0(CallbackTask *);
extern const s32 *D_00455760[];
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern s8 D_004B4B63[];
extern u8 D_004E6560[];
extern s8 D_00511450[];
extern s16 D_005C9F00[];

static inline s32 remaining_frames(s8 kind, u8 index, s32 value)
{
    s32 full;
    if (kind == 0x26) return 0;
    full = D_00455760[kind][index];
    return full == 0 ? 0 : (s32)((u32)full - (u32)value);
}

void FUN_002ebfb0(CallbackTask *task)
{
    SceneSelection selection;
    SceneState *state;
    s8 *src;
    u8 mode;
    u16 flags;
    s32 kind;
    s8 index;
    s32 remaining;
    s32 value;
    s32 id;
    SceneTick tick;
    state = task->state;
    if (D_004B4B63[0] == 0) {
        flags = D_00492FCE[0];
        mode = 1;
    } else {
        flags = D_00493086[0];
        mode = 2;
    }
    if ((flags & 0xffff) & 1) {
        FUN_002b5fd0(0x80004800040000ULL, mode);
    }
    FUN_0027daf0(state->dialog, &selection);
    kind = FUN_0027dae0(state->dialog);
    state->selector = selection.selector;
    src = selection.flags;
    state->flags[0] = src[0];
    state->flags[1] = src[1];
    state->flags[2] = src[2];
    state->flags[3] = src[3];
    state->flags[4] = src[4];
    state->flags[5] = src[5];
    state->flags[6] = src[6];
    state->time = selection.time;
    index = state->selector;
    value = state->time;
    { u8 n = index; remaining = remaining_frames(kind, n, value); }
    state->remaining = remaining;
    FUN_002ebbd0(state);
    if (FUN_0027dab0(state->dialog) == 4 && (D_00492FCE[D_004B4B63[0] * 0x5C] & 0x1000)) {
        FUN_0027db20(state->dialog);
        FUN_001f0830(6, 0);
        FUN_001f0810(10, 0);
        tick = D_002EBFA0;
        if (tick == 0) tick = 0;
        task->tick = tick;
    } else if (FUN_0027daa0(state->dialog) == 1) {
        id = D_005C9F00[0];
        FUN_00299240(id);
        D_00511450[0] = (s8)id;
        if (state->reload != 0) {
            FUN_002a8ce0(id, D_004E6560 + (s16)id * 0x1210 + 0x80);
        } else if (FUN_001f04c0(id) == 0) {
            FUN_002a8ce0(id, D_004E6560 + (s16)id * 0x1210 + 0x80);
        }
        FUN_001f0830(8, 0);
        FUN_001f0810(-1, 0);
        { SceneTick cb = D_002EBFA0; task->tick = cb == 0 ? (SceneTick)0 : cb; }
    }
}
