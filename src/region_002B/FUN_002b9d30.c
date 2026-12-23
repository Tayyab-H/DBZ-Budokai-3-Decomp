#include "m2c_prelude.h"
#include <stddef.h>

typedef struct tcb_record tcb_record;
typedef void (*FrameCallback)(tcb_record *);

typedef struct MenuLabelPosition {
    f32 lane[4];
} MenuLabelPosition;

typedef struct MenuTranslationRef {
    u8 prefix[0x1C];
    const MenuLabelPosition *position;
} MenuTranslationRef;

typedef struct MenuSlotRef {
    u32 unused;
    const MenuTranslationRef *translation;
} MenuSlotRef;

typedef struct MenuSlotEntry {
    const MenuSlotRef *resource;
    u32 unused;
} MenuSlotEntry;

typedef struct MenuSlotRows {
    u8 prefix[0x104];
    MenuSlotEntry slots[7];
} MenuSlotRows;

typedef struct MenuTreeRoot {
    u8 prefix[0x1C];
    const MenuSlotRows *rows;
} MenuTreeRoot;

typedef struct MenuState {
    u8 prefix[0x3C];
    tcb_record *main_draw;
    u8 pad40[4];
    void *widgets[19];
    u8 pad90[8];
    tcb_record *overlay_draw;
    u8 pad9c[4];
    tcb_record *marker_draw;
    tcb_record *detail_draw;
    u8 padA8[0xC];
    tcb_record *final_draw;
    u8 padB8[0x8C];
    tcb_record *finish_draw;
    u8 pad148[4];
    MenuTreeRoot *label_tree;
    u8 pad150[0x124];
    u32 priority_base, task_match;
    u8 pad27c[4];
    s32 mode;
    u8 pad284[4];
    s32 target_row;
    u8 pad28c[0xC];
    s32 round;
    s32 slot_numbers[7];
    u8 pad2b8[0x1C];
    s32 ticks;
    u8 pad2d8[0xB8];
    MenuLabelPosition positions[7];
} MenuState;

typedef struct MenuCommand {
    s8 target;
    u8 flags;
    s16 resource_index, display_slot, duration;
} MenuCommand;

typedef union MenuCommands {
    u128 alignment[11];
    MenuCommand entries[22];
} MenuCommands;

typedef char MenuLayout[(offsetof(MenuState, label_tree)==0x14c &&
    offsetof(MenuState, priority_base)==0x274 && offsetof(MenuState, round)==0x298 &&
    offsetof(MenuState, ticks)==0x2d4 && offsetof(MenuState, positions)==0x390 &&
    offsetof(MenuSlotRows,slots)==0x104 && sizeof(MenuCommands)==0xb0)?1:-1];

extern MenuState *D_00470910;
extern const MenuCommands D_00455F20;
extern const s32 *const D_00455760[];
extern s8 D_004B4B41[];
extern const char D_0046EDA0[], D_0046EDB0[], D_0046EDC0[],
    D_0046EDD0[], D_0046EDE0[], D_0046EDF0[];
extern void FUN_0028ee90(void *, void *, void *, void *, const MenuCommand *, u32, u32, u32);
extern void FUN_0028eb90(void *, f32, f32);
extern void FUN_0028ebf0(void *, s32, const MenuLabelPosition *);
extern tcb_record *register_tcb(FrameCallback, FrameCallback, u32, u32, u32, const char *);
extern void FUN_0028eb20(void), FUN_0028eae0(void), FUN_0028ea80(void);
extern void FUN_002bb2a0(tcb_record *), FUN_002bb150(tcb_record *), FUN_002bb490(tcb_record *);

void FUN_002b9d30(void)
{
    MenuCommands commands = D_00455F20;
    MenuState *menu;
    s32 value, target_ticks, bias;
    f32 baseline;

    if (D_00470910->mode == 0)
        commands.entries[20].target = -1;
    menu = D_00470910;
    FUN_0028ee90((u8 *)menu + 0x38, (u8 *)menu + 0x14C,
        (u8 *)menu + 0x158, (u8 *)menu + 0x168,
        commands.entries, menu->priority_base, menu->task_match, 0x600000u);

    FUN_0028eb90(D_00470910->widgets[0], (f32)D_00470910->round, 0.0f);
    menu = D_00470910;
    value = menu->ticks;
    FUN_0028eb90(menu->widgets[2], (f32)(value / 10000), 0.0f);
    bias = value >= 10000 ? 10000 : 0;
    FUN_0028eb90(D_00470910->widgets[1], (f32)(value % 10000 + bias), 0.0f);

    menu = D_00470910;
    target_ticks = D_00455760[menu->target_row][menu->round];
    value = target_ticks != 0 ? (s32)((u32)target_ticks - (u32)value) : 0;
    if (D_004B4B41[0] == 6 && menu->mode == 0)
        value = 0;
    FUN_0028eb90(menu->widgets[4], (f32)(value / 10000), 0.0f);
    bias = value >= 10000 ? 10000 : 0;
    FUN_0028eb90(D_00470910->widgets[3], (f32)(value % 10000 + bias), 0.0f);

    FUN_0028eb90(D_00470910->widgets[5], (f32)D_00470910->slot_numbers[0], 0.0f);
    FUN_0028eb90(D_00470910->widgets[6], (f32)D_00470910->slot_numbers[0], 0.0f);
    FUN_0028eb90(D_00470910->widgets[7], (f32)D_00470910->slot_numbers[1], 0.0f);
    FUN_0028eb90(D_00470910->widgets[8], (f32)D_00470910->slot_numbers[1], 0.0f);
    FUN_0028eb90(D_00470910->widgets[9], (f32)D_00470910->slot_numbers[2], 0.0f);
    FUN_0028eb90(D_00470910->widgets[10], (f32)D_00470910->slot_numbers[2], 0.0f);
    FUN_0028eb90(D_00470910->widgets[11], (f32)D_00470910->slot_numbers[3], 0.0f);
    FUN_0028eb90(D_00470910->widgets[12], (f32)D_00470910->slot_numbers[3], 0.0f);
    FUN_0028eb90(D_00470910->widgets[13], (f32)D_00470910->slot_numbers[4], 0.0f);
    FUN_0028eb90(D_00470910->widgets[14], (f32)D_00470910->slot_numbers[4], 0.0f);
    FUN_0028eb90(D_00470910->widgets[15], (f32)D_00470910->slot_numbers[5], 0.0f);
    FUN_0028eb90(D_00470910->widgets[16], (f32)D_00470910->slot_numbers[5], 0.0f);
    FUN_0028eb90(D_00470910->widgets[17], (f32)D_00470910->slot_numbers[6], 0.0f);
    FUN_0028eb90(D_00470910->widgets[18], (f32)D_00470910->slot_numbers[6], 0.0f);

    menu = D_00470910;
    baseline = menu->label_tree->rows->slots[0].resource->translation->position->lane[1];
    menu->positions[0].lane[0] = 0.0f;
    D_00470910->positions[0].lane[1] = 0.0f;
    D_00470910->positions[0].lane[2] = 0.0f;
    D_00470910->positions[0].lane[3] = 1.0f;
    value = 1;
    do {
        D_00470910->positions[value].lane[0] = 0.0f;
        D_00470910->positions[value].lane[1] =
            D_00470910->label_tree->rows->slots[value].resource->translation->position->lane[1] - baseline;
        D_00470910->positions[value].lane[2] = 0.0f;
        D_00470910->positions[value].lane[3] = 1.0f;
        FUN_0028ebf0(D_00470910->widgets[5 + 2 * value], 1, &D_00470910->positions[value]);
        FUN_0028ebf0(D_00470910->widgets[6 + 2 * value], 1, &D_00470910->positions[value]);
        ++value;
    } while (value < 7);

    D_00470910->main_draw = register_tcb((FrameCallback)FUN_0028eb20, 0, D_00470910->priority_base + 0x01u,
        2u, D_00470910->task_match, D_0046EDB0);
    D_00470910->overlay_draw = register_tcb((FrameCallback)FUN_0028eae0, 0, D_00470910->priority_base + 0x18u,
        2u, D_00470910->task_match, D_0046EDC0);
    D_00470910->finish_draw = register_tcb((FrameCallback)FUN_0028ea80, 0, D_00470910->priority_base + 0x43u,
        2u, D_00470910->task_match, D_0046EDD0);
    D_00470910->marker_draw = register_tcb(FUN_002bb2a0, 0, D_00470910->priority_base + 0x1Au,
        2u, D_00470910->task_match, D_0046EDE0);
    D_00470910->detail_draw = register_tcb(FUN_002bb150, 0, D_00470910->priority_base + 0x1Bu,
        2u, D_00470910->task_match, D_0046EDA0);
    D_00470910->final_draw = register_tcb(FUN_002bb490, 0, D_00470910->priority_base + 0x1Fu,
        2u, D_00470910->task_match, D_0046EDF0);
}
