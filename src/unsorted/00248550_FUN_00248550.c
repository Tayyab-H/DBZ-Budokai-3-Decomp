#include "m2c_prelude.h"
#include "vector_math.h"

typedef union EventVector {
    u128 align;
    f32 v[4];
} EventVector;

typedef struct SceneAnimEvent {
    u8 *owner_position;
    EventVector *vector;
    u8 reserved08[0x18];
    s16 kind;
    s16 argument;
    u8 reserved24[8];
} SceneAnimEvent;

extern void *memset_001258f8(void *, s32, u32);
extern void FUN_0020d780(void *);
extern void FUN_002183f0(s32, s32);
extern void FUN_00218440(s32, void *);
extern void configure_character_animation_event(s32, s32, s32);

void FUN_00248550(u8 *actor, s32 mode)
{
    SceneAnimEvent event;
    EventVector initial;
    EventVector direction;
    s32 peer = *(s32 *)(actor + 0x1354);

    memset_001258f8(&event, 0, sizeof(event));
    FUN_0020d780(&initial);
    event.vector = &initial;
    event.owner_position = actor + 0x130;
    event.kind = 9;
    event.argument = 0;

    if (mode == 2) {
        s32 kind = 1;
        FUN_002183f0(kind, (s32)(u32)&event);
        configure_character_animation_event(peer, 1, 0x3B);
    }
    if (mode == 3) {
        s32 kind = 1;
        FUN_002183f0(kind, (s32)(u32)&event);
        {
            EventVector *to = &direction;
            const u8 *from = actor + 0xD0;
            /* Original VU0 copy of the actor direction into the event vector. */
            asm volatile {
                lqc2 vf1, 0(from)
                sqc2 vf1, 0(to)
            }
        }
        normalize_vector3_in_place(direction.v);
        event.owner_position = actor + 0x130;
        event.vector = &direction;
        FUN_00218440(2, &event);
        configure_character_animation_event(peer, 1, 0x3B);
    }
}
