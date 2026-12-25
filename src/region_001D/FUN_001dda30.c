#include "m2c_prelude.h"
#include "character_animation_distance_delta.h"

typedef struct AnimationProgress {
    s16 initial_ticks;
    s16 local_ticks;
    s16 combined_ticks;
    s16 best_combined;
} AnimationProgress;

#define S8_AT(p, off) (*(s8 *)((p) + (off)))
#define S16_AT(p, off) (*(s16 *)((p) + (off)))
#define S32_AT(p, off) (*(s32 *)((p) + (off)))
#define ACTOR_AT(p, off) (*(u8 **)((p) + (off)))
#define STATUS_INDEX(actor, linked) ((linked) != 0 ? S32_AT(ACTOR_AT((actor), 0x1358), 0x1350) : S32_AT((actor), 0x1350))
#define TICKS(data, i, offset) S16_AT((data) + (u32)(i) * 0x48, (offset))

extern u8 *D_00470570;
extern void FUN_00226030(s32, s32 *);

void FUN_001dda30(u8 *actor)
{
    union { u128 alignment; s32 words[2]; } event;
#define payload event.words
    s32 row, linked_flag, limit, in_arc;
    s32 elapsed;
    s32 int_aux, sum, j0, recorded, current_best, peer_index, actor_index;
    u8 *base, *partner;
    AnimationProgress *progress;
    f32 direction, adjustment;
    partner = ACTOR_AT(actor, 0x1354);
    ++S32_AT(actor, 0x1A24);
    base = D_00470570;
    row = STATUS_INDEX(actor, S8_AT(actor, 0x2015));
    ++TICKS(base, row, 0x8980);

    linked_flag = S8_AT(actor, 0x2015);
    base = D_00470570;
    elapsed = TICKS(base, STATUS_INDEX(actor, linked_flag), 0x8980);
    int_aux = TICKS(base, STATUS_INDEX(actor, linked_flag), 0x897E);
    TICKS(base, STATUS_INDEX(actor, linked_flag), 0x8982) = (s16)(int_aux + elapsed);
    linked_flag = S8_AT(actor, 0x2015);
    base = D_00470570;
    recorded = TICKS(base, STATUS_INDEX(actor, linked_flag), 0x8982);
    progress = (AnimationProgress *)(base + (u32)STATUS_INDEX(actor, linked_flag) * 0x48 + 0x897E);
    if (progress->best_combined < recorded) progress->best_combined = recorded;
    payload[0] = S32_AT(partner, 0x1350);
    payload[1] = S32_AT(actor, 0x1A24) + S32_AT(actor, 0x1A28);
    FUN_00226030(6, (s32 *)payload);
    if (S16_AT(D_00470570, 0x8944) == 0) {
        if (S32_AT(actor, 0x1A24) < 5) {
            limit = S32_AT(actor, 0x1A24);
        } else {
            limit = 5;
        }
        if (S8_AT(partner, 0x2019) != 0) {
            S8_AT(partner, 0x2019) = 0;
            apply_character_animation_distance_delta(-500.0f, (void *)actor, 4);
        } else if (S8_AT(partner, 0x2010) == 0) {
            f32 heading, degrees, whole_turn, fraction, front_min, distance_add;
            s32 heading_word, index, ceiling, scale, rating;
            u8 *table, *row_data;
            ceiling = 45;
            adjustment = 200.0f;
            table = ACTOR_AT(partner, 0x1CF8);
            whole_turn = 65536.0f;
            heading = (f32)S32_AT(actor, 0x17AC);
            index = S32_AT(partner, 0xBA4);
            front_min = 90.0f;
            degrees = 360.0f;
            rating = ((s8 (*)[20])(table + 0xDD))[index][0];
            scale = ceiling - rating * 5;
            distance_add = (f32)(limit * scale);
            adjustment += distance_add;
            direction = degrees * (heading / whole_turn);
            if (!(direction <= front_min) && direction < 270.0f) in_arc = 1; else in_arc = 0;
            if (in_arc) adjustment *= 0.5f;
            apply_character_animation_distance_delta(-adjustment, (void *)partner, 0);
        }
    }
}
