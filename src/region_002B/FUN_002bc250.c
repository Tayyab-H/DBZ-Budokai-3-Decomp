#include "m2c_prelude.h"

typedef void (*MenuCallback)(u8 *);
typedef union {
    s32 words[4];
    s16 half[8];
} MenuPrompt;
typedef struct {
    s32 a;
    s16 b, c;
    s32 d;
    s16 e, f;
    s32 g, h;
} MenuSelectionPrompt;
typedef struct { void *number; void *echo; } MenuNumberPair;
typedef struct {
    u8 prefix[0x38];
    u8 prompt_widget[0x20];
    MenuNumberPair numbers[7];
    u8 pad90[0x2C];
    void *points_widget;
    u8 padC0[0x8C];
    u8 prompt_context[0xC];
    u8 prompt_aux[0x10];
    u8 prompt_owner[0x10C];
    s32 prompt_channel;
    s32 prompt_layer;
    u8 pad27C[0x20];
    s32 spent[7];
    s32 starting_spent[7];
    u8 pad2D4[0x12C];
    s32 point_limit;
    s32 points;
    s32 selected;
} MenuScene;

extern MenuScene *D_00470910;
extern s8 D_004B4B63[];
extern u16 D_00492FCE[], D_00492FD2[], D_00493032[];
extern MenuPrompt D_00455DE0;
extern MenuSelectionPrompt D_00456000;
extern f32 D_004E0614[];
extern void FUN_002b5fd0(s64, s32);
extern void FUN_0028ee90(void *, void *, void *, void *, void *, s32, s32, s32);
extern void FUN_00143f20(s32, s32, f32);
extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern void FUN_0028eb90(void *, f32, f32);
extern void FUN_002bc120(u8 *);
extern void FUN_002bc000(u8 *);

#define SHOW_PROMPT(packet) FUN_0028ee90(D_00470910->prompt_widget, D_00470910->prompt_context, D_00470910->prompt_aux, D_00470910->prompt_owner, (packet), D_00470910->prompt_channel, D_00470910->prompt_layer, 0x600000)
#define MENU_SOUND(id) do { FUN_00143f20(0, 0, *D_004E0614); if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0, 0, (id), 0); } while (0)

void FUN_002bc250(u8 *task)
{
    MenuPrompt confirm_prompt;
    MenuSelectionPrompt selection_prompt;
    s32 selected;
    s32 next;
    s32 pad;
    s32 pad_offset;
    u16 buttons;
    u16 horizontal, vertical;
    s32 direction;
    MenuCallback callback;

    selected = D_00470910->selected;
    pad = *D_004B4B63;
    pad_offset = pad * 0x5C;
    buttons = D_00492FCE[pad_offset];
    horizontal = D_00492FD2[pad_offset];
    vertical = D_00493032[pad_offset];
    direction = horizontal | vertical;
    if (buttons & 1) {
        FUN_002b5fd0(0x0040004080800000ULL, (u8)(1u << pad));
        return;
    }
    if (buttons & 0x5000) {
        confirm_prompt = D_00455DE0;
        if (D_00470910->points != 0) {
            SHOW_PROMPT(&confirm_prompt);
            MENU_SOUND(6);
            if (FUN_002bc120 == 0) callback = 0;
            else callback = FUN_002bc120;
            *(MenuCallback *)(task + 0x1C) = callback;
            return;
        }
        confirm_prompt.half[2] = (s16)0x8010;
        SHOW_PROMPT(&confirm_prompt);
        MENU_SOUND(3);
        if (FUN_002bc000 == 0) callback = 0;
        else callback = FUN_002bc000;
        *(MenuCallback *)(task + 0x1C) = callback;
        return;
    }
    if (direction & 0x20) {
        s32 item_offset = selected * 4;
        if (D_00470910->points <= 0 || *(s32 *)((u32)item_offset + (u32)D_00470910 + 0x29Cu) >= 20) {
            MENU_SOUND(6);
            return;
        }
        MENU_SOUND(2);
        --D_00470910->points;
        ++*(s32 *)((u32)item_offset + (u32)D_00470910 + 0x29Cu);
        FUN_0028eb90(D_00470910->points_widget, (f32)D_00470910->points, 0.0f);
        FUN_0028eb90(D_00470910->numbers[selected].number, (f32)*(s32 *)((u32)item_offset + (u32)D_00470910 + 0x29Cu), 0.0f);
        FUN_0028eb90(D_00470910->numbers[selected].echo, (f32)*(s32 *)((u32)item_offset + (u32)D_00470910 + 0x29Cu), 0.0f);
        return;
    }
    if (direction & 0x80) {
        s32 item_offset = selected * 4;
        if (D_00470910->points == D_00470910->point_limit ||
            *(s32 *)((u32)item_offset + (u32)D_00470910 + 0x29Cu) <= *(s32 *)((u32)item_offset + (u32)D_00470910 + 0x2B8u)) {
            MENU_SOUND(6);
            return;
        }
        MENU_SOUND(2);
        ++D_00470910->points;
        --*(s32 *)((u32)item_offset + (u32)D_00470910 + 0x29Cu);
        FUN_0028eb90(D_00470910->points_widget, (f32)D_00470910->points, 0.0f);
        FUN_0028eb90(D_00470910->numbers[selected].number, (f32)*(s32 *)((u32)item_offset + (u32)D_00470910 + 0x29Cu), 0.0f);
        FUN_0028eb90(D_00470910->numbers[selected].echo, (f32)*(s32 *)((u32)item_offset + (u32)D_00470910 + 0x29Cu), 0.0f);
        return;
    }

    switch (direction & 0x50) {
    case 0x10:
        next = (selected + 6) % 7;
        break;
    case 0x40:
        next = (selected + 1) % 7;
        break;
    default:
        return;
    }
    MENU_SOUND(2);
    selection_prompt = D_00456000;
    selection_prompt.b = next + 0x25;
    selection_prompt.e = (next + 8) | 0x8000;
    SHOW_PROMPT(&selection_prompt);
    D_00470910->selected = next;
}
