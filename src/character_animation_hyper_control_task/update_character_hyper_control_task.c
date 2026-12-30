#include "m2c_prelude.h"
#include <stddef.h>

typedef struct HyperTask HyperTask;

typedef struct {
    u8 pad00[0x1AB4];
    HyperTask *control_task;
    u8 pad1AB8[0x558];
    s8 transition_stop;
} HyperCharacter;

typedef union {
    f32 packed;
    u32 word;
    u8 channel[4];
} HyperColor;

typedef struct {
    HyperCharacter *character;
    s32 mode;
    f32 progress;
    HyperColor color_a, color_b;
    f32 weight;
} HyperPayload;

struct HyperTask {
    u8 pad00[0x30];
    HyperPayload payload;
};

typedef struct {
    u8 pad00[0x88EC];
    s32 pause;
    f32 step;
    u8 pad88F4[0x24];
    f32 clock;
} HyperRenderClock;

typedef struct {
    f32 weight;
    u32 key;
    u32 first, second;
} HyperOutput;

typedef char HyperLayout[(offsetof(HyperTask, payload) == 0x30 &&
                         offsetof(HyperPayload, weight) == 0x14 &&
                         offsetof(HyperCharacter, transition_stop) == 0x2010 &&
                         offsetof(HyperRenderClock, clock) == 0x8918 &&
                         sizeof(HyperOutput) == 16) ? 1 : -1];

extern HyperRenderClock *D_00470570;
extern f32 sinf_0011f4c0(f32);
extern void retire_tcb_record(HyperTask *);
extern void insert_character_state_record_by_unsigned_key(u8 *, u8 *);

void update_character_hyper_control_task(HyperTask *task)
{
    HyperRenderClock *clock = D_00470570;
    HyperColor color_a, color_b;
    HyperOutput output;
    f32 low = 0.64f, high = 0.87f;
    HyperPayload *payload = &task->payload;
    f32 weight = payload->weight;
    HyperCharacter *character = payload->character;
    f32 progress;
    color_a = payload->color_a;
    color_b = payload->color_b;
    progress = payload->progress;
    if (progress <= 30.0f) {
        f32 ratio = progress / 30.0f;
        low *= ratio;
        high *= ratio;
        weight *= ratio;
        if (clock->pause == 0) {
            if (payload->mode < 2)
                payload->progress = progress + clock->step;
            else
                payload->progress = progress - clock->step;
        }
    }

    switch (payload->mode) {
    case 0:
        {
            f32 now = clock->clock;
            if ((f32)(s32)now / 45.0f ==
                (f32)(s32)(now - clock->step) / 45.0f)
                break;
        }
        payload->mode = 1;
        /* fall through */
    case 1:
        {
            f32 sine = sinf_0011f4c0((clock->clock / 45.0f) * 3.1415927f);
            f32 remaining, ar, br;
            u32 first_red, second_red;
            sine = sine < 0.0f ? -sine : sine;
            first_red = color_a.channel[0];
            remaining = 1.0f - sine;
            ar = 200.0f * sine;
            ar += (f32)first_red * remaining;
            color_a.channel[0] = (u8)(u32)ar;
            color_a.channel[1] = (u8)(u32)(50.0f * sine + (f32)(u32)color_a.channel[1] * remaining);
            color_a.channel[2] = (u8)(u32)(20.0f * sine + (f32)(u32)color_a.channel[2] * remaining);
            second_red = color_b.channel[0];
            br = 255.0f * sine;
            br += (f32)second_red * remaining;
            color_b.channel[0] = (u8)(u32)br;
            color_b.channel[1] = (u8)(u32)(240.0f * sine + (f32)(u32)color_b.channel[1] * remaining);
            color_b.channel[2] = (u8)(u32)(240.0f * sine + (f32)(u32)color_b.channel[2] * remaining);
            weight = low * remaining + high * sine;
            if (!character->transition_stop) {
                payload->progress = 30.0f;
                payload->mode = 2;
                payload->weight = weight;
                payload->color_a = color_a;
                payload->color_b = color_b;
            }
        }
        break;
    case 2:
        if (payload->progress <= 0.0f) {
            character->control_task = 0;
            retire_tcb_record(task);
        }
        break;
    }
    output.key = 0x2000U;
    output.weight = weight;
    output.first = color_a.word;
    output.second = color_b.word;
    insert_character_state_record_by_unsigned_key((u8 *)character, (u8 *)&output);
}