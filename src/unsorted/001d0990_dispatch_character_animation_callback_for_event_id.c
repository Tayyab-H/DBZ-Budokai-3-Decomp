#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u16 event;
    s16 count;
    const void *data;
} AnimationCallbackRow;

typedef struct {
    u8 pad00[0x28];
    s32 count;
    const AnimationCallbackRow *rows;
} AnimationCallbackTable;

typedef struct {
    u8 pad00[0x1BC];
    f32 prior_frame;
} AnimationCallbackActor;

typedef void (*AnimationCallback)(const AnimationCallbackRow *, f32, f32);
extern const AnimationCallback D_004692E0[];

typedef char CallbackLayouts[(sizeof(AnimationCallbackRow)==8 && offsetof(AnimationCallbackTable,rows)==0x2C) ? 1 : -1];

void dispatch_character_animation_callback_for_event_id(const AnimationCallbackActor *actor,
                                                        const AnimationCallbackTable *table,
                                                        u32 event, f32 frame)
{
    s32 i = 0;
    const AnimationCallbackRow *row, *first;
    s32 count = table->count;

    if (i < count) {
        first = table->rows;
        row = first;
        do {
            if (event == row->event) {
                D_004692E0[event](&first[i], actor->prior_frame, frame);
                break;
            }
            i++;
            row++;
        } while (i < count);
    }
}
