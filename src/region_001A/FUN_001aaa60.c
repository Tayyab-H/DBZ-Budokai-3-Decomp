#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    s16 count;
    s16 selected_count;
    u8 padding[2];
    s8 side;
    s8 is_alternate;
    u8 **entries;
    u8 **selected;
    s16 *selected_index;
    s16 *event_index;
} AnimationSelection;

typedef struct {
    s32 actor_index;
    s32 animation_event;
} AnimationEvent;

typedef char SelectionLayout[(sizeof(AnimationSelection) == 24 &&
    offsetof(AnimationSelection, side) == 6 &&
    offsetof(AnimationSelection, entries) == 8 &&
    offsetof(AnimationSelection, selected) == 12 &&
    offsetof(AnimationSelection, selected_index) == 16 &&
    offsetof(AnimationSelection, event_index) == 20) ? 1 : -1];

extern void FUN_001a8bd0(u8 *packet);
extern s32 FUN_001e9400(void *packet);
extern void FUN_00226030(s32 code, const void *packet);
extern u8 *allocate_pool_block(s32 size, u32 flags, const char *name, s32 line);
extern void release_pool_block(void *allocation);
extern s32 test_character_animation_event_condition(void *actor, s32 event_index, u32 flags);
extern const char D_00468230[];
extern u8 *D_00470570;
extern u8 D_00495A40[];

#define WORD(obj, off) (*(s32 *)((obj) + (off)))
#define HALF(obj, off) (*(s16 *)((obj) + (off)))
#define FLOAT(obj, off) (*(f32 *)((obj) + (off)))
#define PTR(obj, off) (*(u8 **)((obj) + (off)))
#define SLOT(obj, index) ((obj) + ((u32)(index) * 16u))
#define ACTOR_OFFSET(side) (((u32)(s32)(side) * 257u) << 5)

static inline u8 *allocate_animation_selection(AnimationSelection *packet,u8 *current)
{
    u8 ***selected_field;
    u8 *allocation=allocate_pool_block(HALF(current,0xE)*8,1,D_00468230,0x2FF);
    selected_field=&packet->selected;
    *selected_field=(u8 **)allocation;
    packet->selected_index=(s16 *)((u8 *)*selected_field+HALF(current,0xE)*4);
    packet->event_index=(s16 *)((u8 *)packet->selected_index+HALF(current,0xE)*2);
    packet->count=HALF(current,0xE);
    packet->entries=(u8 **)(current+0x40);
    FUN_001a8bd0((u8 *)packet);
    return allocation;
}

typedef struct { s32 flags; s32 previous_time; s32 battle_time; u8 *animation; } AnimationHistorySlot;
typedef struct { u8 before08[8]; u8 *animation; } AnimationOwner;
typedef struct {
    u8 before46[0x46];
    s16 side;
    u8 before1E4[0x1E4-0x48];
    AnimationOwner *owner;
    u8 *current;
    s32 mode, timer, event_state;
    AnimationHistorySlot history[32];
    s32 write_index, read_index;
    u8 before40C[12];
    s32 pending;
} AnimationState;
typedef char AnimationStateLayout[(offsetof(AnimationState,side)==0x46 && offsetof(AnimationState,owner)==0x1E4 && offsetof(AnimationState,history)==0x1F8 && sizeof(AnimationHistorySlot)==0x10 && offsetof(AnimationState,write_index)==0x3F8 && offsetof(AnimationState,read_index)==0x3FC && offsetof(AnimationState,pending)==0x40C) ? 1 : -1];

void FUN_001aaa60(AnimationState *state)
{
    AnimationSelection selection __attribute__((aligned(16)));
    AnimationEvent event __attribute__((aligned(16)));
    u8 *current;
    u8 *selected;
    u8 *old_actor;
    u8 *actor;
    u8 *allocation;
    s32 selection_index;
    s16 side;
    u8 ***selected_field;
    s16 *selected_count;

    current = state->current;
    if (current == 0)
        return;
    if (state->pending > 0)
        return;

    if (HALF(current, 0xE) == 0) {
        AnimationOwner *first;
        state->mode = 0;
        first = state->owner;
        state->current = first != 0 ? first->animation : 0;
        state->timer = 0;
        state->history[state->write_index].flags = 0;
        state->history[state->write_index].previous_time = -1;
        state->history[state->write_index].animation = 0;
        state->write_index = (state->write_index + 1) & 0x1F;
        state->pending += 1;
        return;
    }

    if (current != state->owner->animation &&
        current != state->history[state->read_index].animation)
        return;

    side = state->side;
    selection.side = (s8)side;
    old_actor = D_00470570 + ACTOR_OFFSET(side) + 0x830;
    selection.is_alternate = current != state->owner->animation;
    selected_count = &selection.selected_count;
    *selected_count = 0;
    allocation=allocate_animation_selection(&selection,current);
    selected_field=&selection.selected;

    if (*selected_count > 0) {
        selection_index = FUN_001e9400(&selection);
        selected = selection_index < 0 ? 0 : (*selected_field)[selection_index];
    } else {
        selection_index = -1;
        selected = 0;
    }
    release_pool_block(allocation);

    if (selected == 0) {
        if (current != state->owner->animation && selection_index == -2) {
            state->current = D_00495A40;
            state->timer = 0;
            state->mode = 0;
            state->history[state->write_index].flags = 0;
            state->history[state->write_index].animation = state->current;
            state->history[state->write_index].battle_time = (s32)FLOAT(D_00470570, 0x8908);
            state->write_index = (state->write_index + 1) & 0x1F;
        }
        return;
    }

    state->current = selected;
    state->timer = 0;
    side = state->side;
    actor = D_00470570 + ACTOR_OFFSET(side) + 0x830;
    state->event_state = 0;
    if (0 < HALF(state->current, 0xE)) {
        s32 i = 0;
        s32 byte_offset = 0;
        do {
            u8 *entry = PTR(state->current + byte_offset, 0x40);
            if (WORD(entry, 8) & 2) {
                if (test_character_animation_event_condition(actor, HALF(entry, 0x10), 2)) {
                    event.actor_index = WORD(actor, 0x1350);
                    event.animation_event = HALF(entry, 0x10);
                    FUN_00226030(0x30, &event);
                }
            }
            ++i;
            byte_offset += 4;
        } while (i < HALF(state->current, 0xE));
    }

    state->history[state->write_index].flags = 0;
    state->history[state->write_index].animation = state->current;
    state->history[state->write_index].battle_time = (s32)FLOAT(D_00470570, 0x8908);
    if (current == state->history[state->read_index].animation)
        state->history[state->write_index].previous_time = (s32)FLOAT(old_actor, 0xC58);
    else
        state->history[state->write_index].previous_time = -1;
    if (current == state->owner->animation) {
        state->history[state->write_index].flags|=2;
    }
    state->write_index = (state->write_index + 1) & 0x1F;
}
