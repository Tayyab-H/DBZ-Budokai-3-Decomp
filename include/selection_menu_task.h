#ifndef SELECTION_MENU_TASK_H
#define SELECTION_MENU_TASK_H

#include "m2c_prelude.h"

/* Scheduler handoffs use the callback at +0x1C and selection state at +0x34. */
typedef struct SelectionMenuState SelectionMenuState;
typedef struct SelectionMenuTask SelectionMenuTask;
typedef union {
    void (*selection_menu)(SelectionMenuTask *);
    void (*fade_out)(u8 *);
    void (*raw)(void *);
} SelectionCallback;
typedef struct { u8 pad[0x108]; s32 a; u8 pad10c[0x14]; s32 b; } Resources;
typedef struct { u8 pad[4]; s32 source; } Source;
typedef struct { u8 pad[0x14]; Source *source; s32 pad18; Resources *resources; } Root;
struct SelectionMenuState {
    Root *root;
    s32 context, anim, pad0C, node;
    u8 pad14[0x14];
    s32 node2;
    u8 pad2C[4];
    u8 selected, count;
    u16 flags;
    u8 pad34[12];
    f32 value;
    u8 pad44[8];
    void *cue_node;
    s32 audio_route;
    u8 playback_phase;
};
struct SelectionMenuTask {
    u8 pad[0x1C];
    SelectionCallback callback;
    u8 pad20[0x14];
    SelectionMenuState *selection;
};

void FUN_00265800(SelectionMenuState *);
void FUN_00265a00(SelectionMenuTask *);
void FUN_00265bf0(void *);

#endif
