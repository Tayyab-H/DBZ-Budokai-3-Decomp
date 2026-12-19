#include "m2c_prelude.h"
typedef struct EventResult { u8 data[2]; u8 first; u8 second; } EventResult;
typedef struct EventSlot { u8 pad[0x13A4]; s16 selector; } EventSlot;
typedef struct Record { u8 pad[0x830]; EventSlot slot; u8 tail[0x44A]; } Record;
typedef struct State { u8 pad[0x88D8]; s32 count; } State;
M2C_UNK FUN_001a36e0();
M2C_UNK FUN_001a37d0();
M2C_UNK FUN_001afab0();
M2C_UNK dispatch_animation_event_selector_query();
M2C_UNK remove_animation_event_subscriptions_matching_masks();
extern State *D_00470570;
void FUN_001af9a0(void)
{
    Record *record;
    u8 *first;
    u8 *second;
    State *base;
    s32 i;
    s32 selector;
    EventSlot *slot;
    s16 event;
    EventResult result;
    base = D_00470570;
    i = 0;
    if (0 < base->count) {
        record = (Record *)base;
        first = &result.first;
        second = &result.second;
        do {
            event = record->slot.selector;
            slot = &record->slot;
            if (event > -1) {
                dispatch_animation_event_selector_query(&result, event, 0);
                selector = slot->selector;
                if (selector == -1) {
                    selector = 0;
                    do {
                        FUN_001afab0(&result, selector);
                        selector += 1;
                    } while (selector < 2);
                } else {
                    FUN_001a37d0(selector, *first);
                    FUN_001a36e0(selector, *second);
                }
            }
            i += 1;
            record++;
        } while (i < base->count);
    }
    remove_animation_event_subscriptions_matching_masks(0, -1, 0);
}
