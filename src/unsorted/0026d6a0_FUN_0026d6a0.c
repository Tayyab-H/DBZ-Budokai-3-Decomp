#include "m2c_prelude.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
    u8 pad00[0x1c];
    uintptr_t callback;
    u8 pad20[0x10];
    s32 transition;
} MenuTask;

typedef struct {
    s32 command;
    u32 reserved04;
    s32 ticks;
} MenuTrack;

typedef struct {
    s32 commands[3];
    s32 ticks[3];
    s32 command238;
    u32 reserved23c;
} MenuModeSelection;

typedef struct {
    s32 command;
    u32 reserved04;
    s32 tick;
    u32 reserved0c;
    MenuModeSelection modes;
} MenuOptions;

typedef struct {
    u8 pad000[0x18];
    MenuTask *task;
    u8 pad01c[0x38];
    s32 selected;
    u8 pad058[0x38];
    MenuTrack track090;
    u8 pad09c[0x24];
    s32 command0c0;
    u8 pad0c4[4];
    s32 tick0c8;
    u8 pad0cc[0x24];
    s32 command0f0;
    u8 pad0f4[4];
    s32 tick0f8;
    u8 pad0fc[4];
    s32 control100;
    u8 pad104[0x1c];
    s32 command120;
    u8 pad124[4];
    s32 tick128;
    u8 pad12c[0x84];
    s32 command1b0;
    u8 pad1b4[4];
    s32 tick1b8;
    u8 pad1bc[0x24];
    s32 command1e0;
    u8 pad1e4[4];
    s32 tick1e8;
    u8 pad1ec[0x24];
    MenuOptions options;
    s32 command240;
    u8 pad244[4];
    s32 tick248;
    u8 pad24c[4];
    s32 control250;
} MenuScene;

#define SIZECHECK(sym, T, f, o) typedef char sym[(offsetof(T, f) == (o)) ? 1 : -1]
SIZECHECK(TaskCallback, MenuTask, callback, 0x1c);
SIZECHECK(TaskTransition, MenuTask, transition, 0x30);
SIZECHECK(Selected, MenuScene, selected, 0x54);
SIZECHECK(First, MenuScene, track090, 0x90);
SIZECHECK(Opt, MenuScene, options, 0x210);
SIZECHECK(OptMode, MenuOptions, modes, 0x10);
SIZECHECK(Last, MenuScene, control250, 0x250);
#undef SIZECHECK

extern u8 *D_004707E0;
#define SCENE ((MenuScene *)D_004707E0)
extern void *memset_001258f8(void *, s32, u32);
extern void FUN_0026b310(u8 *), FUN_0026b100(u8 *);
extern void FUN_0026aeb0(u8 *);

void FUN_0026d6a0(void)
{
    MenuScene *scene = SCENE;
    MenuTask *task = scene->task;
    s32 *transition = &task->transition;
    MenuOptions *options;
    switch (scene->selected) {
    case 0:
        scene->track090.command = 2;
        scene->track090.ticks = 0;
        scene = SCENE;
        scene->command0c0 = 0xc;
        scene->tick0c8 = 0;
        scene = SCENE;
        scene->command0f0 = 0x42;
        scene->control100 = 0;
        scene->tick0f8 = 0;
        scene = SCENE;
        scene->options.command = 0x37;
        options = &scene->options;
        scene->options.tick = 0;
        memset_001258f8(&options->modes, 0, sizeof(options->modes));
        options->modes.commands[SCENE->selected] = 0x39;
        scene = SCENE;
        scene->command120 = 0xa;
        scene->tick128 = 0;
        scene = SCENE;
        scene->command1b0 = 0xd;
        scene->tick1b8 = 0;
        scene = SCENE;
        scene->command1e0 = 0x13;
        scene->tick1e8 = 0;
        scene = SCENE;
        scene->command240 = 0;
        scene->tick248 = 0;
        scene->control250 = 0;
        task->callback = FUN_0026b310 == 0 ? 0 : (uintptr_t)FUN_0026b310;
        break;
    case 1:
        scene->command120 = 0xa;
        scene->tick128 = 0;
        {
            MenuTrack *track = &SCENE->track090;
            track->command = 2;
            track->ticks = 0;
        }
        scene = SCENE;
        scene->command0c0 = 0xc;
        scene->tick0c8 = 0;
        scene = SCENE;
        scene->command0f0 = 0x42;
        scene->control100 = 0;
        scene->tick0f8 = 0;
        scene = SCENE;
        scene->options.command = 0x37;
        options = &scene->options;
        scene->options.tick = 0;
        memset_001258f8(&options->modes, 0, sizeof(options->modes));
        options->modes.commands[SCENE->selected] = 0x39;
        scene = SCENE;
        scene->command1b0 = 0xd;
        scene->tick1b8 = 0;
        scene = SCENE;
        scene->command1e0 = 0x13;
        scene->tick1e8 = 0;
        scene = SCENE;
        scene->command240 = 0;
        scene->tick248 = 0;
        scene->control250 = 0;
        task->callback = FUN_0026b100 == 0 ? 0 : (uintptr_t)FUN_0026b100;
        break;
    case 2:
        *transition = 0;
        task->callback = FUN_0026aeb0 == 0 ? 0 : (uintptr_t)FUN_0026aeb0;
        break;
    }
}
