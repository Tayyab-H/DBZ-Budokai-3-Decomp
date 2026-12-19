#ifndef BUDOKAI3_PREVIEW_PANEL_TASK_H
#define BUDOKAI3_PREVIEW_PANEL_TASK_H

#include "m2c_prelude.h"

/* Scheduler task payloads shared by the preview update and draw callbacks. */
typedef struct PreviewTask PreviewTask;
typedef struct {
    u8 pad00[0x40];
    f32 u_min;
    u8 pad44[4];
    f32 u_max;
} PreviewSprite;
typedef struct PreviewNode PreviewNode;
struct PreviewNode { u8 pad00[0x2C]; PreviewNode *child; PreviewSprite *sprite; };
typedef struct {
    PreviewTask *drawing_task;
    s32 phase;
    f32 frame, duration;
    f32 action_timeout;
    u32 style[5];
    s32 reset_requested;
    s32 selected;
    s32 action;
    s32 character;
} PreviewState;
typedef struct {
    PreviewState *parent;
    PreviewNode *screen;
    PreviewNode *auxiliary;
    PreviewNode *banner;
    PreviewNode *items[5];
    PreviewNode *detail;
    PreviewNode *caption;
    u8 pad2C[0xC];
} PreviewDrawingState;
struct PreviewTask {
    u8 pad00[0x1C];
    void (*callback)(PreviewTask *);
    u8 pad20[0x10];
    union {
        PreviewState preview;
        PreviewDrawingState drawing;
    } data;
};
void FUN_00258d40(PreviewState *, s32);
void FUN_002591e0(PreviewTask *);

#endif
