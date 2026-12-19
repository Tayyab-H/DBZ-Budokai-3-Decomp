#include "m2c_prelude.h"
#include <stddef.h>

typedef struct tcb_record tcb_record;
typedef struct CollectRenderNode CollectRenderNode;
typedef void (*FrameCallback)(tcb_record *);
struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    u32 priority;
    FrameCallback frame_callback, retire_callback;
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};
typedef struct {
    u8 pad00[0xc4];
    tcb_record *tasks[32];
    u8 pad144[0x94];
    CollectRenderNode *nodes[32];
    u8 pad258[0x1c];
    s32 first_kind;
    s32 second_kind;
    u8 pad27c[0x19c];
    s32 window;
    s32 entry_count;
} MenuState;
typedef struct {
    s8 target;
    u8 flags;
    s16 resource_index, display_slot, duration;
} MenuCommand;
typedef union {
    s128 bits;
    MenuCommand commands[2];
} MenuCommands;

typedef char layout_menu[(offsetof(MenuState, nodes) == 0x1d8 &&
    offsetof(MenuState, window) == 0x418 &&
    offsetof(MenuState, first_kind) == 0x274) ? 1 : -1];

extern s8 D_004B4B63[];
extern u8 D_00492FCE[], D_00492FD2[], D_00493032[];
extern f32 D_004E0614[];
extern MenuState *D_00470910;
extern const MenuCommands D_00455F10;
extern s32 FUN_00143f20(s32, s32, f32);
extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern void FUN_0028ee90(void *, void *, void *, void *, const MenuCommand *, s32, s32, s32);
extern void FUN_002b5fd0(u64, u8);
extern void FUN_002b98d0(s32);
extern void FUN_002bccd0(tcb_record *);
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern void retire_tcb_record(tcb_record *);

void FUN_002ba2a0(tcb_record *record)
{
    s32 player;
    s32 pad_offset;
    u16 pressed, key0, key1;
    s32 i, next, movement;
    MenuState *state;
    FrameCallback frame;
    MenuCommands requests;

    player = D_004B4B63[0];
    pad_offset = player * 0xb8;
    pressed = *(const u16 *)(D_00492FCE + pad_offset);
    key0 = *(const u16 *)(D_00492FD2 + pad_offset);
    key1 = *(const u16 *)(D_00493032 + pad_offset);
    movement = key0 | key1;
    if (pressed & 1) {
        FUN_002b5fd0(0x0020000000200000ULL, (u8)(1u << player));
        return;
    }
    if (pressed & 0x5000) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f)) {
            FUN_00143d60(0, 0, 5, 0);
        }
        i = 0;
        do {
            if (D_00470910->nodes[i] != 0) {
                collect_render_node_graph(D_00470910->nodes[i], 1);
                D_00470910->nodes[i] = 0;
            }
            if (D_00470910->tasks[i] != 0) {
                retire_tcb_record(D_00470910->tasks[i]);
                D_00470910->tasks[i] = 0;
            }
            ++i;
        } while (i < 32);
        frame = FUN_002bccd0;
        record->frame_callback = frame == 0 ? 0 : frame;
        return;
    }

    state = D_00470910;
    next = state->window;
    switch (movement & 0x50) {
    case 0x10:
        if (next == 0) return;
        --next;
        break;
    case 0x40:
        if (next >= state->entry_count - 6) return;
        ++next;
        break;
    default:
        return;
    }

    FUN_00143f20(0, 0, D_004E0614[0]);
    if (!(D_004E0614[0] <= 0.0f)) {
        FUN_00143d60(0, 0, 2, 0);
    }
    FUN_002b98d0(next);
    requests = D_00455F10;
    if (next == 0) {
        if (D_00470910->nodes[2] != 0) {
            collect_render_node_graph(D_00470910->nodes[2], 1);
            D_00470910->nodes[2] = 0;
        }
        if (D_00470910->tasks[2] != 0) {
            retire_tcb_record(D_00470910->tasks[2]);
            D_00470910->tasks[2] = 0;
        }
    } else if (next == D_00470910->entry_count - 6) {
        if (D_00470910->nodes[3] != 0) {
            collect_render_node_graph(D_00470910->nodes[3], 1);
            D_00470910->nodes[3] = 0;
        }
        if (D_00470910->tasks[3] != 0) {
            retire_tcb_record(D_00470910->tasks[3]);
            D_00470910->tasks[3] = 0;
        }
    }

    state = D_00470910;
    if (state->window == 0) {
        FUN_0028ee90((u8 *)state + 0x38, (u8 *)state + 0x14c,
            (u8 *)state + 0x158, (u8 *)state + 0x168,
            requests.commands, state->first_kind, state->second_kind, 0x600000);
    } else if (state->window == state->entry_count - 6) {
        requests.commands[0].target = 0x26;
        requests.commands[0].resource_index = 0x1f;
        requests.commands[0].display_slot = 5;
        FUN_0028ee90((u8 *)state + 0x38, (u8 *)state + 0x14c,
            (u8 *)state + 0x158, (u8 *)state + 0x168,
            requests.commands, state->first_kind, state->second_kind, 0x600000);
    }
    D_00470910->window = next;
}
