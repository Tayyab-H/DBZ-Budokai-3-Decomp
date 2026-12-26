#include "m2c_prelude.h"
typedef union { u128 align; f32 lane[4]; } Vector;
void *FUN_0020d9f0(s32);
void FUN_0020e530(s32,s32,s32);
void FUN_0020d780(void *);
f32 normalize_vector3_in_place(f32 *);
void FUN_0020e390(s32,const f32 *,s32,u32);
void FUN_0020ccf0(s64,s32);
s32 find_motion_factory_entry(const void *,const char *);
s32 push_vu_register_state(const void *);
s32 pop_vu_register_states(u32);
void rotate_loaded_vu_matrix_about_y(s32);
void motion_matrix_to_quaternion(Vector *,const f32 *);
void write_motion_matrix_from_quaternion(f32 *,const Vector *,const Vector *);
void FUN_0025b340(u8 *arg0) {
    Vector vec; Vector quat; char key[16];
    u8 *out=FUN_0020d9f0(*(s32 *)arg0);
    u8 *params=*(u8 **)(arg0+0x18);
    s16 mode=*(s16 *)(params+0x56);
    switch(mode) {
    case 0: break;
    case 1:
        FUN_0020e530(*(s32 *)arg0,(s32)(out+0x30),1);
        return;
    case 2:
        FUN_0020d780(vec.lane);
        normalize_vector3_in_place(vec.lane);
        FUN_0020e390(*(s32 *)arg0,vec.lane,1,4);
        return;
    case 3: {
        u8 *actor=*(u8 **)(arg0+8);
        u8 *base=actor+0x650;
        f32 *dst=vec.lane;
        u8 *peer=*(u8 **)(actor+0x1354)+0x650;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(peer)
            lqc2 vf2, 0(base)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
        normalize_vector3_in_place(vec.lane);
        FUN_0020e390(*(s32 *)arg0,vec.lane,1,4);
        return;
    }
    case 4: {
        s32 index;
        u8 *matrix;
        FUN_0020ccf0(*(s16 *)(params+0x5A),(s32)key);
        index=find_motion_factory_entry(*(u8 **)(*(u8 **)(*(u8 **)(arg0+8)+0xB88)+4),key);
        push_vu_register_state(0);
        matrix=*(u8 **)(*(u8 **)(*(u8 **)(arg0+8)+0xB88)+0x408)+(u32)index*64u;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf28, 0(matrix)
            lqc2 vf29, 16(matrix)
            lqc2 vf30, 32(matrix)
            lqc2 vf31, 48(matrix)
        }
        rotate_loaded_vu_matrix_about_y(*(s32 *)(*(u8 **)(arg0+8)+0x17A4));
        motion_matrix_to_quaternion(&quat,0);
        pop_vu_register_states(1);
        write_motion_matrix_from_quaternion((f32 *)(out+0x50),&quat,0);

    }
    default: break;
    }
}

