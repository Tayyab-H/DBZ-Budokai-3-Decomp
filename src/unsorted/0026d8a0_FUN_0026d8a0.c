#include "m2c_prelude.h"
#include <stddef.h>

typedef void (*MenuCallback)(u8 *);
typedef struct MenuTask {
    u8 reserved00[0x1C];
    MenuCallback next;
    u8 reserved20[0x10];
    s32 elapsed;
} MenuTask;

typedef struct {
    s32 motion;
    s32 reserved04;
    s32 timer;
    s32 word0C;
    s32 word10;
    u8 pad[0x1C];
} MenuTrack;
typedef struct MenuContext {
    u8 reserved00[0x18];
    MenuTask *task;
    u8 reserved1C[0x34];
    s32 mode;
    u8 pad54[12];
    MenuTrack tracks[11];
    u8 tail[0x10];
} MenuContext;

typedef char MenuOwnerSizeCheck[(sizeof(MenuContext) == 0x280) ? 1 : -1];
typedef char MenuOwnerTaskCheck[(offsetof(MenuContext, task) == 0x18) ? 1 : -1];
typedef char MenuOwnerModeCheck[(offsetof(MenuContext, mode) == 0x50) ? 1 : -1];
typedef char MenuTracksOffsetCheck[(offsetof(MenuContext, tracks) == 0x60) ? 1 : -1];
typedef char MenuTrackStrideCheck[(sizeof(MenuTrack) == 0x30) ? 1 : -1];
typedef char MenuTaskStepCheck[(offsetof(MenuTask, next) == 0x1C) ? 1 : -1];
typedef char MenuTaskTimerCheck[(offsetof(MenuTask, elapsed) == 0x30) ? 1 : -1];

extern u8 *D_004707E0;
extern s32 D_004707F0;
extern void FUN_0026cd50(u8 *);
extern void FUN_0026c9f0(u8 *);
extern void FUN_0026c7c0(u8 *);

void FUN_0026d8a0(void)
{
    u8 *raw_owner = D_004707E0;
    MenuTask *task = ((MenuContext *)raw_owner)->task;
    s32 *elapsed = &task->elapsed;
    MenuContext *menu = (MenuContext *)raw_owner;
    MenuTrack *track;

    /* Retain the retail symbol-null selections. These steps are linked, not optional. */
    switch (menu->mode) {
    case 0:
    case 1:
        task->next = FUN_0026cd50 == 0 ? 0 : FUN_0026cd50;
        break;
    case 2:
        D_004707F0 = 0;
        menu->tracks[4].motion = 10;
        menu->tracks[4].timer = 0;
        track = &((MenuContext *)D_004707E0)->tracks[5];
        track->motion = 12;
        track->word0C = 0;
        track->timer = 0;
        track = &((MenuContext *)D_004707E0)->tracks[7];
        track->motion = 13;
        track->timer = 0;
        track = &((MenuContext *)D_004707E0)->tracks[1];
        track->motion = 2;
        track->timer = 0;
        track = &((MenuContext *)D_004707E0)->tracks[2];
        track->motion = 8;
        track->timer = 0;
        track = &((MenuContext *)D_004707E0)->tracks[3];
        track->motion = 0x2F;
        track->word10 = 0;
        track->timer = 0;
        track = &((MenuContext *)D_004707E0)->tracks[8];
        track->motion = 0x12;
        track->timer = 0;
        task->next = FUN_0026c9f0 == 0 ? 0 : FUN_0026c9f0;
        break;
    case 3:
        task->next = FUN_0026c7c0 == 0 ? 0 : FUN_0026c7c0;
        *elapsed = 0;
        break;
    }
}
