#include "m2c_prelude.h"

typedef union EventPosition {
    u128 alignment;
    f32 xyz[4];
} EventPosition;

typedef struct SideSceneEvent {
    EventPosition position;
    s32 index;
    u8 reserved14[8];
    u32 flags;
    s16 base_id;
    s16 next_id;
    u8 reserved24[12];
} SideSceneEvent;

extern u8 *D_0046FE44;
extern u8 *D_0046FE4C;
extern s8 D_004703F4;
extern u8 *volatile D_00470570;

extern void *memset_001258f8(void *, s32, u32);
extern void FUN_00241280(u8 *);

void FUN_002410d0(s32 index)
{
    SideSceneEvent event;
    u32 side_offset;
    const u8 *bank;
    u8 *side;
    u8 *initial_scene;
    u8 *actor;
    s32 gate;
    f32 tick;
    f32 limit;

    initial_scene = D_00470570;
    side_offset = (u32)index << 7;
    bank = D_0046FE44;
    actor = initial_scene + (u32)index * 0x2020u + 0x830;
    side = (u8 *)bank + side_offset;
    if (initial_scene) {
        gate = *(s16 *)(initial_scene + 0x8944);
    } else {
        gate = 0;
        side_offset = (u32)index << 7;
    }
    if ((gate == 0 || *(s16 *)(D_0046FE4C + 0x91A) != 0) &&
        !(*(f32 *)(actor + 0x17C0) <= 0.0f) &&
        !(*(u32 *)(side + 0x2C) & 1u)) {
        u8 *tick_scene = D_00470570;
        if (tick_scene)
            tick = *(f32 *)(tick_scene + 0x88F0);
        else if (D_004703F4 != 3)
            tick = 1.0f;
        else
            tick = 1.2f;
        *(f32 *)(side + 0x7C) += tick;

        {
            u8 *limit_scene = D_00470570;
            if (limit_scene)
                limit = *(f32 *)(limit_scene + 0x88F0);
            else if (D_004703F4 != 3)
                limit = 1.0f;
            else
                limit = 1.2f;
        }
        if (!(*(f32 *)(side + 0x7C) < 10.0f * limit)) {
            memset_001258f8(&event, 0, sizeof(event));
            {
                const EventPosition *from = *(const EventPosition **)(side + 0x20);
                EventPosition *to = &event.position;
                /* Original VU0 copy into the initialized event buffer. */
                asm volatile {
                    lqc2 vf1, 0(from)
                    sqc2 vf1, 0(to)
                }
            }
            event.next_id = 0x10;
            event.flags = 0x800;
            event.index = index;
            event.base_id = 0;
            FUN_00241280((u8 *)&event);
            *(f32 *)(side + 0x7C) = 0.0f;
        }
    }
}
