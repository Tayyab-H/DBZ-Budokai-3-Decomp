#include "m2c_prelude.h"
#include "vu_matrix_state.h"
typedef struct {u8 prefix[0x40];f32 transform[4][4];u8 tail[0x2140-0x80];} EffectSlot;
extern EffectSlot D_00568C90[];
typedef struct { u8 pad[0x8934]; u8 *actors[2]; } BattleActors;
extern BattleActors *D_00470570;
extern void build_half_angle_quaternion(f32 *,const f32 *,const f32 *);
extern f32 normalize_vector3_in_place(f32 *);
extern void write_motion_matrix_from_quaternion(f32 *,const void *,const void *);
void FUN_0020e120(s32 slot,s32 side) {
    f32 quaternion[4] __attribute__((aligned(16)));
    f32 initial[4] __attribute__((aligned(16)));
    f32 direction[4] __attribute__((aligned(16)));
    f32 saved[4] __attribute__((aligned(16)));
    EffectSlot *entry=&D_00568C90[slot];
    u8 *actor=D_00470570->actors[side];
    u8 *peer=D_00470570->actors[1-side];
    f32 *out=direction;
    u8 *second=peer+0x650;
    u8 *first=actor+0x650;
    initial[0]=0.0f;initial[1]=1.0f;initial[3]=1.0f;initial[2]=0.0f;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1,0(second)
        lqc2 vf2,0(first)
        vsub.xyz vf1,vf1,vf2
        sqc2 vf1,0(out)
    }
    normalize_vector3_in_place(direction);
    build_half_angle_quaternion(quaternion,initial,direction);
    save_vu_matrix_and_load_optional(entry->transform);
    {
        f32 *out=saved;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf31,0(out)
            vmove.xyzw vf28,vf24
            vmove.xyzw vf29,vf25
            vmove.xyzw vf30,vf26
            vmove.xyzw vf31,vf27
        }
    }
    write_motion_matrix_from_quaternion(&entry->transform[0][0],quaternion,saved);
}
