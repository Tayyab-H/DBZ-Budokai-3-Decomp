#include "m2c_prelude.h"
#include <stdint.h>

void FUN_00215230(s16, s16);
f32 normalize_vector3_in_place(f32 *);
typedef struct {
    void *position;
    f32 *direction;
    u8 pad08[4];
    s32 mode;
    s32 actor;
    u8 pad14[0xC];
    s16 type, field22, field24;
} ShotRequest;
extern void (*D_00469CC4[])(ShotRequest *);
extern u8 *D_00470570;
extern u8 D_0044BA90[16];

void FUN_00217070(ShotRequest *arg0)
{
    union { u128 align; f32 lane[4]; } local_direction;
    s32 temp_a2;
    u8 *temp_s0;

    temp_a2 = arg0->actor;
    {
        u8 *base = D_00470570;
        u32 actor_offset = (u32)temp_a2 * 0x2020u;
        temp_s0 = base + actor_offset + 0x830;
    }
    switch (arg0->mode) {
    case 0: {
        u8 *dst;
        u8 *base;
        u8 *src;
        u8 *copy_dst;
        u8 *copy_src;
        FUN_00215230(-1, 0x400);
        copy_src = temp_s0 + 0x650;
        copy_dst = D_0044BA90;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(copy_src)
            sqc2 vf1, 0(copy_dst)
        }
        dst = (u8 *)local_direction.lane;
        src = *(u8 **)(temp_s0 + 0x1354) + 0x650;
        base = D_0044BA90;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            lqc2 vf2, 0(base)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
        normalize_vector3_in_place(local_direction.lane);
        arg0->direction = local_direction.lane;
        break;
    }
    case 1: {
        u8 *dst;
        u8 *src;
        u8 *base;
        src = temp_s0 + 0x650;
        base = D_0044BA90;
        dst = (u8 *)local_direction.lane;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            lqc2 vf2, 0(base)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
        normalize_vector3_in_place(local_direction.lane);
        arg0->direction = local_direction.lane;
        break;
    }
    }
    arg0->type = 0x14;
    arg0->field22 = 0;
    arg0->field24 = 0;
    arg0->position = temp_s0 + 0x650;
    D_00469CC4[0](arg0);
    arg0->position = temp_s0 + 0x6F0;
    D_00469CC4[0](arg0);
    arg0->position = temp_s0 + 0x700;
    D_00469CC4[0](arg0);
    arg0->position = temp_s0 + 0x6B0;
    D_00469CC4[0](arg0);
    arg0->position = temp_s0 + 0x6C0;
    D_00469CC4[0](arg0);
    arg0->position = temp_s0 + 0x680;
    D_00469CC4[0](arg0);
}
