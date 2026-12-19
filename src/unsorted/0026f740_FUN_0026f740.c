#include "m2c_prelude.h"
typedef struct {
    u8 pad00[0xC];
    void *effect;
} MenuTimeline;
typedef struct {
    u8 pad00[0x1C];
    MenuTimeline **timeline;
} MenuTimelineBank;
typedef struct {
    s32 index;
    u8 pad04[4];
    s32 tick;
    s32 hidden;
    u8 pad10[0x20];
} MenuTrack;
typedef struct { s32 selection, left_selection, right_selection; } MenuSelection;
typedef struct {
    u8 pad00[0x14];
    MenuTimelineBank *bank;
    void *resource;
    u8 pad1C[0x14];
    MenuSelection cursor;
    u8 pad3C[4];
    MenuTrack tracks[7];
} InventoryMenu;
extern InventoryMenu *volatile D_004707F8;

typedef struct { s32 countdown; } InventoryTaskData;
typedef struct InventoryTask InventoryTask;
struct InventoryTask {
    u8 pad00[0x1C];
    void (*callback)(InventoryTask *);
    u8 pad20[0x10];
    InventoryTaskData data;
};
extern u16 D_00492FCE[], D_00493086[];
extern f32 D_004E0614[];
extern void FUN_0026f580(void);
extern void FUN_0026f290(void);
extern void FUN_0026fb30(InventoryTask *);
extern void FUN_0026f670(InventoryTask *);
extern void FUN_00143f20(s32, s32, f32);
extern void FUN_00143d60(s32, s32, s32, s32);
extern void FUN_002b5fd0(u64, s32);

#define RESET_TRACK(slot, value) do {     MenuTrack *track = &D_004707F8->tracks[slot];     track->index = (value);     track->tick = 0; } while (0)
#define CUE(kind) do {     FUN_00143f20(0, 0, D_004E0614[0]);     if (!(D_004E0614[0] <= 0.0f)) FUN_00143d60(0, 0, (kind), 0); } while (0)

void FUN_0026f740(InventoryTask *task)
{
    InventoryTaskData *data = &task->data;
    InventoryMenu *menu;
    MenuSelection *input_cursor;
    s32 selection;
    u32 buttons;
    FUN_0026f580();
    FUN_0026f290();
    buttons = D_00492FCE[0] | D_00493086[0];
    if ((buttons & 0x1000) || (buttons & 0x4000)) {
        CUE(5);
        RESET_TRACK(0, 1);
        RESET_TRACK(1, 4);
        menu = D_004707F8;
        menu->tracks[2].hidden = 1;
        menu->tracks[2].tick = 0;
        menu = D_004707F8;
        if (menu->cursor.selection) {
            menu->tracks[3].index = 9;
            menu->tracks[3].tick = 0;
        }
        menu = D_004707F8;
        if (menu->cursor.selection != 13) {
            menu->tracks[4].index = 12;
            menu->tracks[4].tick = 0;
        }
        RESET_TRACK(5, 15);
        RESET_TRACK(6, 19);
        data->countdown = 60;
        task->callback = FUN_0026fb30 == 0 ? 0 : FUN_0026fb30;
        return;
    }
    if (buttons & 1) {
        CUE(3);
        FUN_002b5fd0(0x0010000000040000ULL, 3);
        buttons = 0;
    }
    menu = D_004707F8;
    input_cursor = &menu->cursor;
    selection = menu->cursor.selection;
    switch (buttons & 0x50) {
    case 0x10:
        input_cursor->selection = selection - 1;
        if (selection - 1 < 0) {
            D_004707F8->cursor.selection = 0;
            return;
        }
        menu = D_004707F8;
        menu->cursor.left_selection = menu->cursor.selection;
        menu = D_004707F8;
        menu->cursor.right_selection = menu->cursor.selection + 1;
        menu = D_004707F8;
        menu->tracks[2].hidden = 0;
        menu->tracks[2].index = 3;
        menu->tracks[2].tick = 0;
        menu = D_004707F8;
        if (!menu->cursor.selection) {
            menu->tracks[3].index = 9;
            menu->tracks[3].tick = 0;
        }
        if (selection == 13)
            RESET_TRACK(4, 11);
        RESET_TRACK(5, 14);
        RESET_TRACK(6, 18);
        CUE(2);
        task->callback = FUN_0026f670 == 0 ? 0 : FUN_0026f670;
        break;
    case 0x40:
        input_cursor->selection = selection + 1;
        if (selection + 1 >= 14) {
            D_004707F8->cursor.selection = 13;
            return;
        }
        menu = D_004707F8;
        menu->cursor.left_selection = menu->cursor.selection - 1;
        menu = D_004707F8;
        menu->cursor.right_selection = menu->cursor.selection;
        menu = D_004707F8;
        menu->tracks[2].hidden = 0;
        menu->tracks[2].index = 5;
        menu->tracks[2].tick = 0;
        if (!selection)
            RESET_TRACK(3, 8);
        menu = D_004707F8;
        if (menu->cursor.selection == 13) {
            menu->tracks[4].index = 12;
            menu->tracks[4].tick = 0;
        }
        RESET_TRACK(5, 14);
        RESET_TRACK(6, 18);
        CUE(2);
        task->callback = FUN_0026f670 == 0 ? 0 : FUN_0026f670;
        break;
    }
}
