#include "m2c_prelude.h"
void FUN_00216150(s32);
f32 normalize_vector3_in_place(f32 *);
void or_shared_state_mask_group_b(s32);
typedef union { u128 align; f32 lane[4]; } Vector;
typedef struct {
    void *position;
    f32 *direction;
    u8 pad08[4];
    s32 mode;
    s32 actor;
    u8 pad14[12];
    s16 type, field22, field24;
} ShotRequest;
extern void (*D_00469CC4[])(ShotRequest *);
extern u8 *D_00470570;
extern u8 D_0044BA90[16];
void FUN_00217200(ShotRequest *arg0)
{
    Vector local;
    s32 actor_index = arg0->actor;

    u32 offset = (u32)actor_index * 0x2020u; u8 *actor = D_00470570 + offset + 0x830;
    switch (arg0->mode) {
    case 0:
        or_shared_state_mask_group_b(-1);
        FUN_00216150(arg0->actor);
        {
            u8 *dst = D_0044BA90;
            u8 *src = actor + 0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        {
            u8 *dst = (u8 *)local.lane; u8 *src = *(u8 **)(actor + 0x1354) + 0xD0;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        normalize_vector3_in_place(local.lane);
        arg0->direction = local.lane;
        break;
    case 1:
        {
            u8 *dst = (u8 *)local.lane; u8 *src = actor + 0x650; u8 *base = D_0044BA90;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                lqc2 vf2, 0(base)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(dst)
            }
        }
        normalize_vector3_in_place(local.lane);
        arg0->direction = local.lane;
        break;
    }
    arg0->type = 20;
    arg0->field22 = 0;
    arg0->field24 = 0;
    arg0->position = actor + 0x650;
    D_00469CC4[0](arg0);
    arg0->position = actor + 0x6F0;
    D_00469CC4[0](arg0);
    arg0->position = actor + 0x700;
    D_00469CC4[0](arg0);
    arg0->position = actor + 0x6B0;
    D_00469CC4[0](arg0);
    arg0->position = actor + 0x6C0;
    D_00469CC4[0](arg0);
    arg0->position = actor + 0x680;
    D_00469CC4[0](arg0);
}


