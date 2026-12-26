#include "m2c_prelude.h"
#include <stddef.h>

typedef struct tcb_record MenuTask;
typedef struct {
    s8 mode;
    s8 submode;
    s8 entries[8];
} MenuSlot;
typedef struct {
    u8 prefix[0x328];
    MenuTask *task;
    f32 timer;
    s32 task_port;
    s32 slot_state[4];
    void (*callback)(void);
    u8 pad348[0x34];
    s32 selection;
    s32 port;
} MenuScene;
typedef union {
    struct {
        s16 first_two;
        u8 third;
    } raw;
    s8 value[3];
} MenuSoundTags;

typedef char MenuLayoutChecks[(sizeof(MenuSlot) == 0xA &&
    offsetof(MenuScene, selection) == 0x37C &&
    offsetof(MenuScene, port) == 0x380) ? 1 : -1];

extern MenuScene *D_00470934;
extern u8 D_004B4B40[];
extern const s8 D_00456B20[3][8];
extern const s8 D_00456B30[];
typedef u16 MenuInputRow[0xB8 / sizeof(u16)];
extern MenuInputRow D_00492FCC[], D_00492FCE[], D_00492FD2[];
extern MenuInputRow D_0049302C[], D_00493032[];
extern f32 D_004E0614[];
extern s16 D_00470180;
extern u8 D_00470182;
extern const char D_0046F388[];

extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern s32 FUN_00143f20(s32, s32, f32);
extern void FUN_001a3610(s32);
extern void FUN_002d2e50(u32);
extern void FUN_002d3050(s32, s8 *, s32, s32);
extern void FUN_002d33b0(s32, s32 *, s32, s32, s32);
extern void FUN_002dbfe0(void);
extern void *memcpy_00125740(void *, const void *, u32);
extern MenuTask *register_tcb(void (*)(MenuTask *), void (*)(MenuTask *), u32, u32, u32, const char *);
extern void retire_tcb_record(MenuTask *);
extern void update_indexed_flag_mask(s32, s32, s32);
extern void FUN_002dbf20(MenuTask *);
extern void FUN_002dcc60(void);

void FUN_002db970(void)
{
    MenuSoundTags tags;
    u32 initial_flags;
    MenuScene *scene = D_00470934;
    s32 port = scene->port;
    MenuSlot *active;
    MenuSlot *saved;
    s32 initial_selection;
    MenuInputRow *edge0 = D_00492FCE;
    MenuInputRow *event0 = D_00492FCC;
    u8 *records_base = D_004B4B40;
    MenuInputRow *held1 = D_00493032;
    u32 row_offset = (u32)port * sizeof(MenuSlot);
    u8 *port_records = records_base + row_offset;
    u32 pressed = edge0[(u32)port][0];
    u32 initial_a = event0[(u32)port][0];
    u32 initial_b = D_0049302C[(u32)port][0];
    u32 held_a = D_00492FD2[(u32)port][0];
    u32 held_b = held1[(u32)port][0];
    s8 mode;
    u32 held;
    s32 selection_limit;
    s32 wrap;
    s32 preset_slot = 3;

    selection_limit = 3;
    active = (MenuSlot *)(port_records + 0x2BA86);
    saved = (MenuSlot *)(port_records + 0x2BAA2);
    mode = active->mode;
    initial_flags = initial_a | initial_b;
    held = held_a | held_b;
    initial_selection = scene->selection;

    if (initial_selection == 1 && ((pressed & 0x10U) || (held & 0x10U))) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 2, 0);
        scene->callback = FUN_002dcc60;
        scene->selection = 0;
        return;
    }

    if (scene->selection == 1 && mode == 2) {
        FUN_002dbfe0();
    } else if (pressed & 0x1000U) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 5, 0);
        scene->callback = FUN_002dcc60;
        scene->selection = 0;
    }

    if (pressed & 8U) {
        s32 selection = scene->selection;
        if (selection == 1 && active->mode == 2) {
            u8 *records = records_base + (u32)port * sizeof(MenuSlot);
            MenuSlot *current = (MenuSlot *)(records + 0x2BA86);
            memcpy_00125740(current->entries, D_00456B20[current->mode], 8);
            memcpy_00125740(records + 0x2BAA4, D_00456B30, 8);
        } else if (selection == 2 && active->submode == 1) {
            MenuScene *context;
            update_indexed_flag_mask(port, 1, 0);
            active->submode = 0;
            context = D_00470934;
            context->task = register_tcb(FUN_002dbf20, 0, 0x2100, 0x4000, 2, D_0046F388);
            context->task_port = port;
            context->timer = 0.0f;
        }
    }

    wrap = 1;
    FUN_002d33b0((s32)held, &scene->selection, 0, selection_limit, 0);
    switch (scene->selection) {
    case 1:
        if (active->mode == 2 && (initial_flags & 0xFF00U))
            break;
        FUN_002d3050((s32)held, &active->mode, 3, 1);
        switch (active->mode) {
        case 0:
        case 1: {
            const s8 *base = (const s8 *)&D_00456B20;
            const s8 *preset;
            s32 entry_one = 1;
            active->entries[0] = (base + active->mode * 8)[0];
            active->entries[entry_one] = (base + active->mode * 8)[entry_one];
            preset = base + active->mode * 8;
            active->entries[2] = preset[2];
            active->entries[preset_slot] = (base + active->mode * 8)[preset_slot];
            active->entries[4] = (((const s8 *)&D_00456B20) + active->mode * 8)[4];
            active->entries[5] = (((const s8 *)&D_00456B20) + active->mode * 8)[5];
            active->entries[6] = (((const s8 *)&D_00456B20) + active->mode * 8)[6];
            active->entries[7] = (((const s8 *)&D_00456B20) + active->mode * 8)[7];
            break;
        }
        case 2:
            active->entries[0] = saved->entries[0];
            active->entries[1] = saved->entries[1];
            active->entries[2] = saved->entries[2];
            active->entries[preset_slot] = saved->entries[preset_slot];
            active->entries[4] = saved->entries[4];
            active->entries[5] = saved->entries[5];
            active->entries[6] = saved->entries[6];
            active->entries[7] = saved->entries[7];
            break;
        }
        break;
    case 2:
        FUN_002d3050((s32)(held_a | held_b), &active->submode, 2, wrap);
        if (!active->submode) {
            if (scene->slot_state[port] == -1) {
                MenuScene *context;
                scene->slot_state[port] = 0;
                update_indexed_flag_mask(port, 1, 0);
                context = D_00470934;
                context->task = register_tcb(FUN_002dbf20, 0, 0x2100, 0x4000, 2, D_0046F388);
                context->task_port = port;
                context->timer = 0.0f;
            }
        }
        if (active->submode == 1) {
            scene->slot_state[port] = -1;
            if (scene->task) {
                retire_tcb_record(scene->task);
                scene->task = 0;
            }
            FUN_001a3610(port);
            update_indexed_flag_mask(port, 1, 1);
        }
        break;
    }

    {
        MenuSoundTags *choice;
        u8 *tag_storage;
        u8 third;
        u8 *third_address;
        held = D_00470180;
        third = D_00470182;
        *(s16 *)(choice = &tags) = held;
        tag_storage = (u8 *)choice;
        third_address = &third;
        tag_storage[2] = *third_address;
        switch (initial_selection) {
    case 1: {
        s8 prior_tag = tags.value[initial_selection];
        FUN_002d2e50((u32)(prior_tag + active->mode));
        break;
    }
    case 2:
        FUN_002d2e50((u32)tags.value[initial_selection]);
        break;
    }
    }
    saved->mode = active->mode;
    saved->submode = active->submode;
}
