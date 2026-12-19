#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u8 reserved[0x1C8];
    s16 event_parameter_count_1c8;
    s16 event_parameter_list_1ca[7];
    s16 event_parameter_count_1d8;
    s16 event_parameter_value_1da;
    s16 event_parameter_count_1dc;
    s16 event_parameter_list_1de[7];
    s16 event_parameter_count_1ec;
    s16 event_parameter_list_1ee[7];
    s16 event_parameter_count_1fc;
    s16 event_parameter_list_1fe[7];
    s32 event_parameter_count_20c;
    u32 event_parameter_list_210[7];
    s16 event_parameter_count_22c;
    s16 event_parameter_list_22e[7];
    s16 event_parameter_count_23c;
    s16 event_parameter_value_23e;
    s16 event_parameter_count_240;
    s16 event_parameter_value_242;
    f32 event_parameter_scalar_244;
} CharacterAnimationEventQueue;

typedef char EventQueueLayout[(offsetof(CharacterAnimationEventQueue,event_parameter_count_20c)==0x20C &&
                               offsetof(CharacterAnimationEventQueue,event_parameter_scalar_244)==0x244) ? 1 : -1];

extern CharacterAnimationEventQueue *D_00470588;

typedef struct {
    u16 encoded_time;
    s8 event_type;
    u8 queue_operation;
    u32 parameter_words[2];
    u32 reserved;
} EventParameterRecord;

typedef struct {
    u16 callback_id;
    s16 record_count;
    EventParameterRecord *records;
} EventParameterGroup;

typedef char EventRecordSizeCheck[sizeof(EventParameterRecord)==0x10 ? 1 : -1];
void append_character_animation_event_parameters(f32 previous, f32 next,
                                                 const EventParameterGroup *group)
{
    volatile CharacterAnimationEventQueue *state = D_00470588;
    s32 index = 0;
    s16 count = group->record_count;
    const EventParameterRecord *record;

    while (index < count && (f32)(u32)group->records[index].encoded_time <= previous) {
        ++index;
    }
    if (index < count) {
        while (index < group->record_count &&
               (f32)(u32)(record = &group->records[index])->encoded_time <= next) {
            const u32 *parameter = record->parameter_words;
            switch (parameter[0]) {
                case 0:
                {
                    s32 n = state->event_parameter_count_1c8;
                    if (n < 7) {
                        state->event_parameter_list_1ca[n] = (s16)parameter[1];
                        ++state->event_parameter_count_1c8;
                    }
                    break;
                }
                case 3:
                {
                    s32 n = state->event_parameter_count_1d8;
                    if (n <= 0) {
                        state->event_parameter_value_1da = (s16)parameter[1];
                        ++state->event_parameter_count_1d8;
                    }
                    break;
                }
                case 1:
                {
                    s32 n = state->event_parameter_count_1dc;
                    if (n < 7) {
                        state->event_parameter_list_1de[n] = (s16)parameter[1];
                        ++state->event_parameter_count_1dc;
                    }
                    break;
                }
                case 2:
                {
                    s32 n = state->event_parameter_count_1ec;
                    if (n < 7) {
                        state->event_parameter_list_1ee[n] = (s16)parameter[1];
                        ++state->event_parameter_count_1ec;
                    }
                    break;
                }
                case 4:
                {
                    s32 n = state->event_parameter_count_1fc;
                    if (n < 7) {
                        state->event_parameter_list_1fe[n] = (s16)parameter[1];
                        ++state->event_parameter_count_1fc;
                    }
                    break;
                }
                case 5:
                {
                    s32 n = state->event_parameter_count_20c;
                    if (n < 7) {
                        state->event_parameter_list_210[n] = (u32)parameter[1];
                        ++state->event_parameter_count_20c;
                    }
                    break;
                }
                case 6:
                {
                    s32 n = state->event_parameter_count_22c;
                    if (n < 7) {
                        state->event_parameter_list_22e[n] = (s16)parameter[1];
                        ++state->event_parameter_count_22c;
                    }
                    break;
                }
                case 7:
                {
                    s32 n = state->event_parameter_count_23c;
                    if (n <= 0) {
                        state->event_parameter_value_23e = (s16)parameter[1];
                        ++state->event_parameter_count_23c;
                    }
                    break;
                }
                case 8:
                {
                    s32 n = state->event_parameter_count_240;
                    if (n <= 0) {
                        state->event_parameter_value_242 = (s16)parameter[1];
                        ++state->event_parameter_count_240;
                    }
                    break;
                }
                case 9:
                    state->event_parameter_scalar_244 = (f32)(s32)parameter[1] / 10.0f;
                    break;
                default:
                    break;
            }
            ++index;
        }
    }
}
