#include "m2c_prelude.h"
#include <stddef.h>
#include "vector_math.h"

typedef union { u128 alignment; f32 v[4]; } ShotVector;
typedef struct {
    ShotVector position;
    ShotVector velocity;
    ShotVector target;
    ShotVector bearing;
    void *task;
    f32 elapsed;
    s16 active;
    s16 selector;
    s8 candidate;
    s8 mode;
    s8 character_code;
    s8 render_id;
} ShotSlot;
typedef struct ShotActor ShotActor;
struct ShotActor {
    u8 reserved000[0x150];
    ShotSlot slots[16];
    u8 reserved650[0xD00];
    s32 render_id;
    ShotActor *opponent;
};
typedef struct {
    u8 reserved00[0x30];
    ShotSlot *slot;
} ShotTask;
typedef struct {
    ShotVector end;
    ShotVector start;
    f32 radius;
    s32 active;
    s32 (*callback)(ShotSlot *, u32);
    ShotSlot *slot;
    s16 enabled;
    s16 reserved32;
    s8 opponent_id;
    s8 actor_id;
    s16 effect_kind;
    s32 first_update;
    u8 queue_link[4];
} ShotEvent;
typedef char ShotLayout[(sizeof(ShotSlot) == 0x50 && offsetof(ShotSlot, active) == 0x48 &&
    offsetof(ShotActor, render_id) == 0x1350 && offsetof(ShotActor, opponent) == 0x1354 &&
    sizeof(ShotEvent) == 0x40 && offsetof(ShotEvent, first_update) == 0x38) ? 1 : -1];

extern u8 *D_00470570;
extern void retire_tcb_record(void *);
extern void FUN_001ea240(void *);
extern s32 handle_character_shot_control_event(ShotSlot *, u32);

void update_character_shot_control_task(void *task_record)
{
    ShotTask *task = task_record;
    u8 *scene = D_00470570;
    ShotSlot *slot = task->slot;
    ShotActor *actor = (ShotActor *)(scene + (u32)(s32)slot->character_code * 0x2020u + 0x830);
    const ShotVector *target;
    f32 rate;
    ShotVector delta, movement, velocity_unit;
    ShotEvent event;

    if (*(s32 *)(scene + 0x88EC) != 0 || *(s8 *)(scene + 0x8AB2) != 0)
        return;
    if (slot->active <= 0 || slot->task != task) {
        retire_tcb_record(task);
        return;
    }
    if (slot->mode == 1 && actor->opponent->slots[(s32)slot->candidate].active <= 0)
        slot->mode = 0;

    rate = 0.0f;
    switch (slot->mode) {
    case 0:
        rate = 0.02f;
        if (*(s8 *)((u8 *)actor->opponent + 0x200E) == -1) {
            rate = 0.02f;
        } else {
            rate = 0.02f;
        }
        target = &slot->target;
        break;
    case 1:
        rate = 0.05f;
        target = &actor->opponent->slots[(s32)slot->candidate].position;
        break;
    case 2:
    default:
        if (!(slot->elapsed < 120.0f)) {
            retire_tcb_record(task);
            slot->active = 0;
            slot->task = 0;
            return;
        }
        target = 0;
        break;
    }

    if (target != 0) {
        {
            f32 *out = delta.v;
            const f32 *to = target->v;
            f32 *from = slot->position.v;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(to)
                lqc2 vf2, 0(from)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        }
        normalize_vector3_in_place(delta.v);
        if (dot_product_xyz(delta.v, slot->bearing.v) < 0.0f) {
            s32 next;
            if (!(slot->elapsed <= 12.0f))
                next = 2;
            else
                next = 0;
            slot->mode = (s8)next;
            goto integrate;
        }
        scale_vector4(3.8f, delta.v, delta.v);
        {
            f32 fraction;
            f32 requested = 0.01f + rate * slot->elapsed;
            if (requested < 0.25f) {
                fraction = requested;
            } else {
                fraction = 0.25f;
            }
            {
                f32 *out = slot->velocity.v;
                f32 *old = slot->velocity.v;
                f32 *desired = delta.v;
                u32 bits;
                /* VU0 macro code */
                asm {
                    lqc2 vf1, 0(old)
                    lqc2 vf2, 0(desired)
                    mfc1 bits, fraction
                    qmtc2 bits, vf3
                    vsub.xyz vf2, vf2, vf1
                    vaddax.xyz acc, vf1, vf0x
                    vmaddx.xyz vf1, vf2, vf3x
                    sqc2 vf1, 0(out)
                }
            }
        }
        {
            f32 *out = delta.v;
            const f32 *to = target->v;
            f32 *from = slot->position.v;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(to)
                lqc2 vf2, 0(from)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        }
        if (squared_length_xyz(delta.v) <= 96.04f) {
            slot->mode = 2;
            goto integrate;
        }
        normalize_xyz_copy_and_return_length(delta.v, delta.v);
        normalize_xyz_copy_and_return_length(velocity_unit.v, slot->velocity.v);
        {
            f32 facing = dot_product_xyz(delta.v, velocity_unit.v);
            f32 elapsed = slot->elapsed;
            if (!(elapsed <= 12.0f) && facing < elapsed / 90.0f)
                slot->mode = 2;
        }
    }
integrate:
    scale_vector4(*(f32 *)(scene + 0x88F0), movement.v, slot->velocity.v);
    {
        f32 *old = delta.v;
        f32 *pos = slot->position.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(pos)
            sqc2 vf1, 0(old)
        }
    }
    {
        f32 *move = movement.v;
        f32 *pos = slot->position.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(pos)
            lqc2 vf2, 0(move)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(pos)
        }
    }
    {
        f32 *out = event.end.v;
        f32 *pos = slot->position.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(pos)
            sqc2 vf1, 0(out)
        }
    }
    {
        f32 *out = event.start.v;
        f32 *old = delta.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(old)
            sqc2 vf1, 0(out)
        }
    }
    {
        s32 active;
        s32 opponent_id, first_update;
        event.radius = 6.0f;
        active = slot->active;
        event.callback = handle_character_shot_control_event;
        event.enabled = 1;
        event.slot = slot;
        event.active = active;
        event.reserved32 = 0;
        if (target != 0)
            opponent_id = actor->opponent->render_id;
        else
            opponent_id = -1;
        event.opponent_id = (s8)opponent_id;
        event.actor_id = (s8)actor->render_id;
        event.effect_kind = 0x32;
        if (0.0f == slot->elapsed)
            first_update = 1;
        else
            first_update = 0;
        event.first_update = first_update;
    }
    FUN_001ea240(&event);
    slot->elapsed += *(f32 *)(scene + 0x88F0);
}