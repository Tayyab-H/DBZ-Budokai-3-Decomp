#include "m2c_prelude.h"
void FUN_0020d780(void *output);
f32 normalize_vector3_in_place(f32 *);
typedef union { u128 align; f32 lane[4]; } Vector;
typedef struct {
    void *position;
    f32 *direction;
    u8 pad08[8];
    s32 actor;
    s32 joint;
    s32 peer_joint;
    u8 pad1C[4];
    s16 type, field22, field24;
} ShotRequest;
extern void (*D_00469CC4[])(ShotRequest *);
extern u8 *D_00470570;

static inline void interpolate(void *dst, const void *first, f32 fraction, const void *second)
{
    u32 bits;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, fraction
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0
        vmaddx.xyz vf1, vf2, vf3
        sqc2 vf1, 0(dst)
    }
}
void FUN_002178c0(ShotRequest *arg0)
{
    Vector pos;
    Vector direction;
    Vector view;
    s32 actor_index = arg0->actor;
    s32 joint = arg0->joint;
    s32 peer_joint = arg0->peer_joint;
    u8 *actor = D_00470570 + (u32)actor_index * 0x2020u + 0x830;
    if (peer_joint != -1) {
        interpolate(pos.lane, actor + joint * 16 + 0x7B0, 0.2f, *(u8 **)(actor + 0x1354) + peer_joint * 16 + 0x7B0);
    } else {
        u8 *dst = (u8 *)pos.lane;
        u8 *src = actor + joint * 16 + 0x7B0;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            sqc2 vf1, 0(dst)
        }
    }
    {
        u8 *src = *(u8 **)(actor + 0x1354) + 0x7B0;
        u8 *dst = (u8 *)direction.lane; u8 *base = actor + 0x7B0;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            lqc2 vf2, 0(base)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    normalize_vector3_in_place(direction.lane);
    FUN_0020d780(view.lane);
    arg0->direction = view.lane;
    arg0->position = pos.lane;
    arg0->type = 10;
    arg0->field22 = 0;
    arg0->field24 = 0;
    D_00469CC4[0](arg0);
}


