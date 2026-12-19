#include "m2c_prelude.h"
#include <stddef.h>

typedef struct SelectionActor SelectionActor;
struct SelectionActor {
    u8 pad00[0x1350];
    s32 index;
    SelectionActor *linked, *row_owner;
    u8 pad135C[0x6FC];
    s16 alternate_event;
    u8 pad1A5A[0x5BB];
    s8 use_linked_row;
};

typedef struct { s32 index, mode; } AnimationSelectionEvent;
typedef char AnimationSelectionLayout[
    (offsetof(SelectionActor, linked) == 0x1354 &&
     offsetof(SelectionActor, alternate_event) == 0x1A58 &&
     offsetof(SelectionActor, use_linked_row) == 0x2015 &&
     sizeof(AnimationSelectionEvent) == 8) ? 1 : -1];

extern u8 *D_00470570;
extern void evaluate_character_animation_condition(u8 *, u32);
extern s32 update_character_completion_state(void *);
extern void FUN_00226030(s32, const AnimationSelectionEvent *);

void process_character_animation_selection_events(void *character_state)
{
    SelectionActor *actor = (SelectionActor *)character_state;
    /* The 0xE handler consumes the two 32-bit words in this aligned packet. */
    union { u128 aligned; AnimationSelectionEvent packet; } event;
    s32 code;
    s32 selection_index;
    u8 *render;
    s32 *event_mode;
    SelectionActor *linked = actor->linked;
    event_mode = &event.packet.mode;
    render = D_00470570;
    event.packet.index = linked->index;
    *event_mode = 0;
    selection_index = *(s32 *)(render + 0x8900);
    code = 0x18;
    if (actor->index == selection_index) {
        s16 mode = *(s16 *)(render + 0x7FA);
        if (mode == 8 || mode == 7 || mode == 6) goto check_condition;
        switch (mode) {
        case 5: goto check_condition;
        default: goto done_condition;
        }
check_condition:
        evaluate_character_animation_condition((u8 *)actor, (u32)(s32)mode);
done_condition:
        ;
    }
    if (actor->linked->index != *(s32 *)(render + 0x8900)) {
        s32 row;
        s32 main_selection;
        s16 *properties;
        if (actor->alternate_event != 0) {
            code = 0x19;
            *event_mode = 2;
        }
        if (actor == *(SelectionActor **)(render + 0x8934)) {
            if (*(s16 *)(render + 0x894C) != 0) {
                code = 0x1A;
                *event_mode = 3;
            }
            if (*(s8 *)(render + 0x8AB8) != 0) {
                code = 0x1B;
                *event_mode = 3;
            }
        }
        main_selection = *(s8 *)(render + 0x8AB1);
        if (actor->index == ((main_selection < 0 ? -main_selection : main_selection) - 1)) {
            *event_mode = 1;
        }
        render = D_00470570;
        if (actor->use_linked_row != 0) {
            row = actor->row_owner->index;
        } else {
            row = actor->index;
        }
        /* The actor's index or installed peer selects a 0x48-byte status row. */
        properties = (s16 *)(render + (u32)row * 0x48u + 0x897E);
        if (code >= 0 && code < 0x23) properties[code] = 1;
    }
    if (update_character_completion_state(actor->linked) == 0) {
        FUN_00226030(0xE, &event.packet);
    }
}
