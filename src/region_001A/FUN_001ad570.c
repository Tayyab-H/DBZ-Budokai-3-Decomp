#include "m2c_prelude.h"
#include <stddef.h>

typedef union {
    u128 alignment;
    f32 xyzw[4];
} TaskVec;

typedef struct Actor Actor;
struct Actor {
    u8 pad00[0x40];
    TaskVec position;
    u8 pad50[0x1300];
    s32 index;
    Actor *other;
    Actor *alternate;
    u8 pad135c[0x448];
    s32 angle;
    u8 pad17a8[0x314];
    s16 clip_index;
    u8 pad1abe[0x557];
    s8 alternate_flag;
    u8 pad2016[0xA];
};

typedef struct {
    u8 pad00[0x7E2];
    s16 mode;
    u8 pad7e4[0x4C];
    Actor players[4];
    u8 pad88b0[0x48];
    s32 stage;
    u32 field88fc;
    s32 player_index;
    s32 secondary_index;
    u32 field8908;
    s32 stage_counter;
    s32 stage_counter_2;
    u8 pad8914[0x20];
    Actor *motion_actor;
    Actor *partner_actor;
    u8 pad893c[0x172];
    s8 fade_flag;
} TaskContext;

typedef struct {
    TaskVec eye;
    TaskVec aim;
    s32 enabled;
    s32 motion_kind;
    s32 variant;
    u32 field2c;
    s32 selector_flags;
    u32 clip_file_word;
    s32 clip_index;
    f32 start_frame;
    f32 frame_count;
    f32 blend;
    u32 field48;
    f32 yaw;
} TaskMotionRecord;

typedef char OriginalLayout[(sizeof(Actor) == 0x2020 &&
    sizeof(TaskMotionRecord) == 0x50 &&
    offsetof(TaskContext, players) == 0x830 &&
    offsetof(Actor, angle) == 0x17A4 &&
    offsetof(Actor, clip_index) == 0x1ABC &&
    offsetof(TaskContext, motion_actor) == 0x8934 &&
    offsetof(TaskContext, fade_flag) == 0x8AAE) ? 1 : -1];

extern TaskContext *D_00470570;
extern s32 D_00470574;
extern s8 D_004B4B59[];
extern void dispatch_character_operation_callback(s32, void *);
extern void dispatch_character_action_callback(s32, void *);
extern void FUN_001e9d10(void);
extern void FUN_00226030(s32, void *);
extern void FUN_001a8770(s32, TaskMotionRecord *);
extern s32 select_character_audio_variant_and_request(s32, s32);
extern u32 get_character_slot_word_0x270c(s32);
extern void *memset_001258f8(void *, s32, u32);

void FUN_001ad570(void)
{
    s32 event_control[4];
    TaskMotionRecord base_record, one_actor_record, one_default_record;
    TaskMotionRecord pair_actor_record, pair_default_record, solo_record;
    TaskContext *state = D_00470570;

    state->stage = 6;
    state->stage_counter = 0;
    state->stage_counter_2 = 0;
    dispatch_character_operation_callback(3, 0);
    dispatch_character_action_callback(7, 0);
    if (D_00470574 != 0)
        FUN_001e9d10();
    event_control[0] = 0;
    FUN_00226030(0x28, event_control);
    FUN_00226030(0x29, event_control);
    FUN_00226030(0x2B, event_control);

    switch (state->mode) {
    case 0: {
        Actor *actor;
        FUN_00226030(0x1E, 0);
        actor = &state->players[0];
        if (actor->alternate_flag != 0)
            actor = actor->alternate;
        state->motion_actor = actor->other;
        state->partner_actor = actor;
        memset_001258f8(&base_record, 0, sizeof(base_record));
        base_record.motion_kind = 5;
        base_record.enabled = 1;
        base_record.aim.xyzw[2] = 20.0f;
        base_record.variant = 1;
        base_record.eye.xyzw[1] = 55.0f;
        base_record.aim.xyzw[3] = 1.0f;
        base_record.eye.xyzw[2] = 45.0f;
        base_record.eye.xyzw[3] = 1.0f;
        base_record.frame_count = 800.0f;
        base_record.aim.xyzw[0] = 0.0f;
        base_record.aim.xyzw[1] = 0.0f;
        base_record.eye.xyzw[0] = 0.0f;
        FUN_001a8770(1, &base_record);
        select_character_audio_variant_and_request(8, -1);
        goto done;
    }
    case 1: {
        Actor *actor;
        if (state->player_index < 0)
            goto mode_one_no_player;
        state->fade_flag = 0;
        FUN_00226030((s32)((u32)state->player_index + 0x1CU), 0);
        actor = &state->players[state->player_index];
        state->motion_actor = actor;
        state->partner_actor = actor->other;
        if (actor->clip_index < 0)
            goto mode_one_static;
        {
            Actor *actor = state->motion_actor;
            TaskVec *to;
            const TaskVec *from;
            memset_001258f8(&one_actor_record, 0, sizeof(one_actor_record));
            one_actor_record.clip_file_word = get_character_slot_word_0x270c(actor->index);
            one_actor_record.clip_index = actor->clip_index;
            one_actor_record.enabled = 1;
            one_actor_record.motion_kind = 7;
            one_actor_record.selector_flags = 8;
            one_actor_record.blend = 0.5f;
            one_actor_record.start_frame = 0.0f;
            one_actor_record.yaw = 360.0f * ((f32)actor->angle / 65536.0f);
            to = &one_actor_record.aim;
            from = &actor->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(from)
                sqc2 vf1, 0(to)
            }
            FUN_001a8770(1, &one_actor_record);
        }
        goto mode_one_audio;
mode_one_static:
            memset_001258f8(&one_default_record, 0, sizeof(one_default_record));
            one_default_record.motion_kind = 5;
            one_default_record.enabled = 1;
            one_default_record.aim.xyzw[2] = 55.0f;
            one_default_record.aim.xyzw[3] = 1.0f;
            one_default_record.eye.xyzw[2] = 8.0f;
            one_default_record.eye.xyzw[3] = 1.0f;
            one_default_record.frame_count = 240.0f;
            one_default_record.variant = 0;
            one_default_record.aim.xyzw[0] = 0.0f;
            one_default_record.aim.xyzw[1] = 0.0f;
            one_default_record.eye.xyzw[0] = 0.0f;
            one_default_record.eye.xyzw[1] = 0.0f;
            FUN_001a8770(1, &one_default_record);
mode_one_audio:
        select_character_audio_variant_and_request(7, -1);
        goto done;
mode_one_no_player:
        state->fade_flag = 1;
        FUN_00226030(0x1F, 0);
        select_character_audio_variant_and_request(9, -1);
        goto done;
    }
    case 2:
    case 5: {
        if (state->player_index >= 0)
            goto pair_has_player;
        state->fade_flag = 1;
        FUN_00226030(0x1F, 0);
        select_character_audio_variant_and_request(9, -1);
        goto done;
pair_has_player:
        state->fade_flag = 0;
        if (state->secondary_index >= 0)
            goto pair_main;
        if (state->mode != 5)
            goto pair_solo;
        if (D_004B4B59[0] != 3)
            goto pair_solo;
pair_main: {
        Actor *pair_actor;
        FUN_00226030((s32)((u32)state->player_index + 0x1CU), 0);
        pair_actor = &state->players[state->player_index];
        state->motion_actor = pair_actor;
        state->partner_actor = pair_actor->other;
        if (pair_actor->clip_index < 0)
            goto pair_static;
        }
        {
            Actor *actor = state->motion_actor;
            TaskVec *to;
            const TaskVec *from;
            memset_001258f8(&pair_actor_record, 0, sizeof(pair_actor_record));
            pair_actor_record.clip_file_word = get_character_slot_word_0x270c(actor->index);
            {
                s32 clip_index = actor->clip_index;
                pair_actor_record.enabled = 1;
                pair_actor_record.motion_kind = 7;
                pair_actor_record.selector_flags = 8;
                pair_actor_record.blend = 0.5f;
                pair_actor_record.clip_index = clip_index;
                pair_actor_record.start_frame = 0.0f;
            }
            pair_actor_record.yaw = 360.0f * ((f32)actor->angle / 65536.0f);
            from = &actor->position;
            to = &pair_actor_record.aim;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(from)
                sqc2 vf1, 0(to)
            }
            FUN_001a8770(1, &pair_actor_record);
        }
        goto pair_audio;
pair_static:
            memset_001258f8(&pair_default_record, 0, sizeof(pair_default_record));
            pair_default_record.motion_kind = 5;
            pair_default_record.enabled = 1;
            pair_default_record.aim.xyzw[2] = 55.0f;
            pair_default_record.aim.xyzw[3] = 1.0f;
            pair_default_record.eye.xyzw[2] = 8.0f;
            pair_default_record.eye.xyzw[3] = 1.0f;
            pair_default_record.frame_count = 240.0f;
            pair_default_record.variant = 0;
            pair_default_record.aim.xyzw[0] = 0.0f;
            pair_default_record.aim.xyzw[1] = 0.0f;
            pair_default_record.eye.xyzw[0] = 0.0f;
            pair_default_record.eye.xyzw[1] = 0.0f;
            FUN_001a8770(1, &pair_default_record);
pair_audio:
        select_character_audio_variant_and_request(7, -1);
        goto done;
pair_solo: {
            Actor *solo_actor;
            FUN_00226030(0x1E, 0);
            solo_actor = &state->players[state->player_index];
            state->motion_actor = solo_actor;
            state->partner_actor = solo_actor->other;
        }
        memset_001258f8(&solo_record, 0, sizeof(solo_record));
        solo_record.motion_kind = 5;
        solo_record.enabled = 1;
        solo_record.aim.xyzw[2] = 20.0f;
        solo_record.variant = 1;
        solo_record.eye.xyzw[1] = 55.0f;
        solo_record.aim.xyzw[3] = 1.0f;
        solo_record.eye.xyzw[2] = 45.0f;
        solo_record.eye.xyzw[3] = 1.0f;
        solo_record.frame_count = 800.0f;
        solo_record.aim.xyzw[0] = 0.0f;
        solo_record.aim.xyzw[1] = 0.0f;
        solo_record.eye.xyzw[0] = 0.0f;
        FUN_001a8770(1, &solo_record);
            select_character_audio_variant_and_request(8, -1);
        goto done;
    }
    }
done:
    return;
}
