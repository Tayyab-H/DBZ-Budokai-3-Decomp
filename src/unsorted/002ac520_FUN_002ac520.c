#include "m2c_prelude.h"

typedef struct {
    u8 pad[8];
    s32 duration;
    u8 tail[4];
} TrackFrame;
typedef struct {
    u8 pad[0x14];
    TrackFrame *frames;
} Track;
typedef struct {
    u8 first[0x44];
    Track *tracks[16];
    u8 tail[0x20E0 - 0x84];
} Slot;
typedef struct { Slot slots[4]; } Group;
typedef struct {
    s32 repeat_count, frame, track, slot;
} Command;
typedef struct {
    u8 pad[0x68];
    s32 timeline[2];
} EventState;
typedef struct {
    u8 pad0[0x2c];
    Command *command;
    u8 pad30[8];
    EventState *event;
} Input;
typedef struct {
    s32 *index;
    u8 pad4[0xc];
    s32 (*callback)(u8 *, void *);
    u8 pad14[0x16];
    s8 slot, repeat_count;
    f32 position, limit;
    s32 selector;
    f32 step;
} Owner;

extern Group D_005ABA80[];
extern f32 D_004708F0[2];
s32 FUN_002ac3d0(u8 *, void *);

s32 FUN_002ac520(u8 *owner_raw, void *context)
{
    Owner *owner = (Owner *)owner_raw;
    Input *input = (Input *)context;
    Command *cmd = input->command;
    s32 slot = cmd->slot;
    Slot *entry = &D_005ABA80[*owner->index].slots[slot];
    EventState *event;
    s32 selector;
    s32 duration;
    s32 *running;

    owner->slot = (s8)slot;
    owner->selector = (s32)((((u32)cmd->track + 1) << 16) | (u32)cmd->frame);
    owner->position = -owner->step;
    selector = owner->selector;
    owner->limit = (f32)(*(Track **)((u8 *)entry->tracks + ((u32)(((s32)selector >> 16) - 1) << 2)))->frames[(u16)selector].duration;
    owner->repeat_count = (s8)cmd->repeat_count;
    selector = owner->selector;
    event = input->event;
    duration = (*(Track **)((u8 *)entry->tracks + ((u32)(((s32)selector >> 16) - 1) << 2)))->frames[(u16)selector].duration;
    running = event->timeline;
    if (running[1] == 0) {
        *running = (s32)((u32)duration + (u32)(s32)D_004708F0[*owner->index]);
    } else {
        *running = (s32)((u32)*running + (u32)duration);
    }
    running[1] = 1;
    owner->callback = FUN_002ac3d0;
    return FUN_002ac3d0((u8 *)owner,input);
}
