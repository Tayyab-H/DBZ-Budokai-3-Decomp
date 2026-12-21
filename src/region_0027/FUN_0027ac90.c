#include "m2c_prelude.h"
#include <stddef.h>
#ifndef MENU_MN_CSSUBSTAT_H
#define MENU_MN_CSSUBSTAT_H
typedef enum CsSubFlag {
    CSSUB_OFF,
    CSSUB_ON
} CsSubFlag;
#endif

typedef struct RenderNode RenderNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct RenderTimeline RenderTimeline;
typedef struct tcb_record tcb_record;

typedef struct {
    u8 pad00[0x1C];
    RenderTimeline **preview_timelines;
} SelectionResources;

typedef struct {
    u8 pad00[8];
    SelectionResources *resources;
    u8 *resource_base;
} SelectionMenu;

typedef struct {
    s8 stage;
    u8 pad01[2];
    s8 choice_changed;
    s8 character;
    s8 costume;
    u8 input_flags;
    u8 side;
    u8 choice_slot;
    u8 pad09;
    u8 mode;
    u8 pad0B;
    u8 selection_flags;
    u8 finish_mode;
    u8 pad0E[2];
    u64 enabled;
    u8 pad18[0x10];
    u8 *wheel_task;
    tcb_record *visual_task;
    void *preview_task;
    u8 pad34[0x18];
    RenderNode *preview_node;
    u8 pad50[0x1C];
    u8 choice_record[12];
    u8 *profile_row;
} SelectionOwner;

typedef char SelectionOwnerSize[(sizeof(SelectionOwner) == 0x80) ? 1 : -1];
typedef char SelectionSideOffset[(offsetof(SelectionOwner, side) == 7) ? 1 : -1];
typedef char SelectionEnabledOffset[(offsetof(SelectionOwner, enabled) == 0x10) ? 1 : -1];
typedef char SelectionWheelOffset[(offsetof(SelectionOwner, wheel_task) == 0x28) ? 1 : -1];
typedef char SelectionPreviewOffset[(offsetof(SelectionOwner, preview_node) == 0x4C) ? 1 : -1];
typedef char SelectionRecordOffset[(offsetof(SelectionOwner, choice_record) == 0x6C) ? 1 : -1];
typedef char SelectionProfileOffset[(offsetof(SelectionOwner, profile_row) == 0x78) ? 1 : -1];

s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
s8 FUN_0027d3b0(s16, s16);
void FUN_00280e40(tcb_record *, s16);
void FUN_002b7230(void *, s16, s16);
void FUN_002e8540(s8 *, s32, s16);
s8 FUN_002f92e0(void *);
void FUN_002f92f0(u8 *, s64, s32);
u32 advance_pseudorandom_state(u32);
RenderNode *acquire_render_record_node(RenderTimeline *, f32);
void collect_render_node_graph(CollectRenderNode *, s32);
void *memcpy_00125740(void *, const void *, s32);
void set_resource_translation_context(u8 *, s32);

extern s16 D_0046B560[];
extern s8 D_0046B610[];
extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C;
extern u8 *D_00470810;
extern u16 D_00492FCC[], D_00492FCE[], D_00492FD2[], D_00493032[];
extern u16 D_00493084[], D_00493086[], D_0049308A[], D_004930EA[];
extern s8 D_004B4B5C[], D_004B4B5E[];
extern f32 D_004E0614[];
extern s8 D_0058F660[];
extern s16 D_0058F664[];
extern s8 D_0058F668[];
extern u8 D_0058F66E[], D_0058F670[];
extern s16 D_005C9F00[];

static inline void store_selection(SelectionOwner *owner)
{
    s16 side = (s16)owner->side;
    D_0058F664[side] = owner->character;
    D_0058F668[side] = owner->costume;
    D_0058F66E[side] = owner->selection_flags;
    D_0058F670[side] = owner->finish_mode;
}

static inline void apply_costume(SelectionOwner *owner)
{
    s8 costume = FUN_0027d3b0(owner->side, 0);
    owner->costume = costume;
    owner->profile_row[owner->character + 0x420] = costume;
}

static inline void play_selection_cue(s32 route, s32 cue)
{
    FUN_00143f20(route, 0, D_004E0614[0]);
    if (!(D_004E0614[0] <= 0.0f)) {
        FUN_00143d60(route, 0, cue, 0);
    }
}

static inline void update_preview_animation(SelectionOwner *owner)
{
    FUN_00280e40(owner->visual_task, owner->character);
    FUN_002b7230(owner->preview_task, D_0046B560[owner->character], owner->costume);
}

#define RESTORE_PROFILE_SELECTION(owner) do { \
    (owner)->character = ((s8 *)(owner)->profile_row)[0xB60]; \
    (owner)->costume = (owner)->profile_row[(owner)->character + 0x420]; \
    store_selection(owner); \
    apply_costume(owner); \
} while (0)

#define REBUILD_PREVIEW_NODE(owner, menu) do { \
    u8 *base = (menu)->resource_base; \
    RenderNode *old; \
    D_00470704 = base; \
    D_0047070C = 0x3000; \
    D_00470708 = 0; \
    set_resource_translation_context(base, 0x3000); \
    D_00470238 = 0; \
    old = (owner)->preview_node; \
    if (old != 0) { \
        collect_render_node_graph((CollectRenderNode *)old, 1); \
    } \
    (owner)->preview_node = acquire_render_record_node( \
        *(RenderTimeline **)((u8 *)(menu)->resources->preview_timelines + (((owner)->character + 0x69) * 4)), 0.0f); \
} while (0)

static inline void copy_choice_record(SelectionOwner *owner)
{
    s32 character = owner->character;
    u8 *profile_record = owner->profile_row;
    memcpy_00125740(owner->choice_record, (profile_record + character * 12) + 0x258, 12);
}

void FUN_0027ac90(u8 *owner_bytes)
{
    SelectionOwner *owner = (SelectionOwner *)owner_bytes;
    SelectionMenu *menu = (SelectionMenu *)D_00470810;
    s8 *selection_state = D_0058F660;
    u16 buttons, repeats, held;
    s8 queued;

    if ((s8)FUN_002f92e0(owner->wheel_task) == 2) {
        return;
    }
    if (!(owner->input_flags & 8)) {
        u8 flags = owner->input_flags;
        s32 pad_left = flags & 2;
        s32 pad_right;
        s32 first_edge;
        if (pad_left != 0) {
            first_edge = D_00492FCE[0];
        } else {
            first_edge = 0;
        }
        pad_right = flags & 4;
        buttons = (u16)first_edge;
        {
            u32 other_edge;
            if (pad_right != 0) {
                other_edge = D_00493086[0];
            } else {
                other_edge = 0;
            }
            buttons |= (u16)other_edge;
        }
        repeats = (u16)(pad_left ? (D_00492FD2[0] | D_00493032[0]) : 0);
        repeats |= (u16)(pad_right ? (D_0049308A[0] | D_004930EA[0]) : 0);
        held = (u16)(pad_left ? D_00492FCC[0] : 0);
        held |= (u16)(pad_right ? D_00493084[0] : 0);
    } else {
        buttons = 0;
        repeats = 0;
        held = 0;
    }

    queued = selection_state[owner->side + 0xC];
    if (queued != -1) {
        owner->costume = queued;
        selection_state[owner->side + 0xC] = -1;
        store_selection(owner);
        apply_costume(owner);
        FUN_002b7230(owner->preview_task, D_0046B560[owner->character], owner->costume);
    }

    if (buttons & 0x4000) {
        u8 mode;
        s64 side_nonzero;
        play_selection_cue(0, 3);
        owner->stage = 5;
        RESTORE_PROFILE_SELECTION(owner);
        if (owner->mode != 1) {
            s32 side = owner->side;
            if (D_0046B560[owner->character] == -1) {
                s16 choices[38];
                s16 count;
                s32 i;
                s16 *choice;
                u64 enabled;
                enabled = owner->enabled;
                count = 0;
                i = 0;
                choice = choices;
                do {
                    if (enabled & (1ULL << i)) {
                        *choice++ = (s16)i;
                        ++count;
                    }
                    ++i;
                } while (i < 38);
                owner->character = (s8)choices[advance_pseudorandom_state(8) % (u32)count];
                owner->costume = (s8)(advance_pseudorandom_state(8) % (u32)D_0046B610[owner->character]);
                store_selection(owner);
                apply_costume(owner);
                REBUILD_PREVIEW_NODE(owner, menu);
                update_preview_animation(owner);
                owner->choice_changed = 1;
            }
            D_004B4B5C[side] = (s8)D_0046B560[owner->character];
            D_004B4B5E[side] = owner->costume;
        } else {
            D_005C9F00[0] = owner->character;
        }
        mode = owner->mode;
        switch (mode) {
            case 1:
            case 5:
            case 7:
                copy_choice_record(owner);
                break;
            default:
                break;
        }
        side_nonzero = (s8)(owner->side ? CSSUB_ON : CSSUB_OFF);
        switch (owner->mode) {
            case 1:
            case 7:
                return;
            default:
                return;
            case 5: {
                s8 selection = owner->choice_slot == 0 ? -1 : (side_nonzero != 0);
                FUN_002e8540((s8 *)owner->profile_row, (u8)side_nonzero, selection);
                return;
            }
        }
    }

    if ((buttons & 0x8000) && owner->character != 0x26 && (owner->enabled & (1ULL << 38))) {
        play_selection_cue(1, 0xB);
        FUN_002f92f0(owner->wheel_task, 5, -1);
        RESTORE_PROFILE_SELECTION(owner);
        update_preview_animation(owner);
        REBUILD_PREVIEW_NODE(owner, menu);
        return;
    }
    {
        u16 navigation = (u16)repeats;
    if (navigation & 0x50) {
        s32 alternate = (held & 0xC00) != 0;
        u8 mode;
        play_selection_cue(1, 0xB);
        if (navigation & 0x40) {
            FUN_002f92f0(owner->wheel_task, (s16)(alternate ? 3 : 1), -1);
        } else if (navigation & 0x10) {
            FUN_002f92f0(owner->wheel_task, (s16)(alternate ? 4 : 2), -1);
        }
        RESTORE_PROFILE_SELECTION(owner);
        mode = owner->mode;
        switch (mode) {
            case 1:
            case 5:
            case 7:
                copy_choice_record(owner);
                break;
            default:
                break;
        }
        update_preview_animation(owner);
        REBUILD_PREVIEW_NODE(owner, menu);
        return;
    }
    if (navigation & 0xA0) {
        u8 mode = owner->mode;
        s32 delta;
        s16 previous_costume;
        s8 costume;
        switch (mode) {
            case 1:
            case 3:
            case 7:
                return;
            default:
                break;
        }
        delta = 0;
        if (navigation & 0x80) {
            --delta;
        } else if (navigation & 0x20) {
            ++delta;
        }
        previous_costume = owner->costume;
        costume = FUN_0027d3b0(owner->side, (s16)delta);
        owner->costume = costume;
        owner->profile_row[owner->character + 0x420] = costume;
        if (previous_costume != owner->costume) {
            play_selection_cue(0, 2);
            FUN_002b7230(owner->preview_task, D_0046B560[owner->character], owner->costume);
        }
        return;
    }
    }
}
