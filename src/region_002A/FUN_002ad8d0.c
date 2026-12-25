#include "m2c_prelude.h"

typedef struct { s32 index; } Owner;
typedef struct State State;
typedef struct Request Request;
struct State {
    Owner *owner; u8 pre[12]; s32 (*tick)(void *, void *);
    u8 pad[0x16]; s8 slot,repeat; f32 time,duration; s32 frame; f32 speed;
};
typedef struct { s32 repeat; u32 key, sequence; s32 slot; } Params;
typedef struct { u8 pad[0x68]; s32 timeline[2]; } Clock; struct Request { void *fallback; s32 status; u8 a[0x24]; Params *params; u8 b[8]; Clock *clock; };
typedef struct { u8 pad[8]; s32 length; u8 end[4]; } Key;
typedef struct { u8 pad[0x14]; Key *keys; } Sequence;
typedef struct { u8 pad[0x46C]; Sequence *entry; } Motion;
typedef struct { s32 primary, secondary; u8 pad[0x34]; Motion *motion; u8 tail[0x20A0]; } Slot;

extern Slot D_005ABA80[][4];
extern f32 D_004708F0[2];
extern u32 D_004700E0;
s32 FUN_002ad610(void *, void *);

s32 FUN_002ad8d0(void *state_arg, void *request_arg)
{
    State *state = state_arg;
    Request *req = request_arg;
    Params *params = req->params;
    s32 variant = params->slot;
    Slot *slot = &D_005ABA80[state->owner->index][variant];
    s32 frame;
    Clock *clock;
    s32 amount;
    s32 *time;
    s32 sequence;
    s32 key;
    Motion *motion;
    Sequence *selected;
    if ((slot->primary == 0 && slot->secondary == 0) || slot->motion == 0) {
        req->fallback = &D_004700E0;
        req->status = 0;
        return 5;
    }
    state->slot = (s8)variant;
    state->frame = (s32)(((params->sequence + 1) << 16) | params->key);
    state->time = -state->speed;
    frame = state->frame;
    state->duration = (f32)(*(Sequence **)((u8 *)&slot->motion->entry + ((u32)((frame >> 16) - 1) << 2)))->keys[(u16)frame].length;
    state->repeat = (s8)params->repeat;
    frame = state->frame;
    clock = req->clock;
    amount = (*(Sequence **)((u8 *)&slot->motion->entry + ((u32)((frame >> 16) - 1) << 2)))->keys[(u16)frame].length;
    time = clock->timeline;
    if (time[1] == 0) {
        *time = (s32)((u32)amount + (u32)(s32)D_004708F0[state->owner->index]);
    } else {
        *time = (s32)((u32)*time + (u32)amount);
    }
    time[1] = 1;
    state->tick = FUN_002ad610;
    return FUN_002ad610(state, req);
}
