#include "m2c_prelude.h"
typedef union { u128 quad; f32 f[4]; } Vec;
extern void FUN_001c37f0(u8 *,f32 *);
extern void apply_character_animation_constraint_transform(void *,u32);
extern void apply_quaternion_sandwich_with_optional_offset(f32 *,const f32 *,const f32 *,const f32 *);
extern void build_half_angle_quaternion(f32 *,const f32 *,const f32 *);
extern f32 measure_maximum_context_planar_distance(s32);
extern f32 normalize_vector3_in_place(f32 *);
extern s32 pop_vu_register_states(u32);
extern s32 push_vu_register_state(const void *);
extern void rotate_vu_matrix_yz_basis(f32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32,f32 *,const f32 *);
extern void update_character_contact_query_state(void *,s32);
extern u8 D_003F0800[];
typedef struct { s16 mode, frame; } Contact;
extern Vec D_00431410;
extern u8 *D_00470570;
#define F(o) (*(f32 *)(arg0+(o)))
#define I(o) (*(s32 *)(arg0+(o)))
void FUN_001bc4d0(u8 *arg0) {
    f32 elapsed, speed;
    Vec quaternion, rotated, base;
    u8 *control;
    f32 weight;
    Vec *dst; Vec *src;
    elapsed=*(f32 *)(D_00470570+0x88f0)*F(0xc9c);
    FUN_001c37f0(arg0,(f32 *)(arg0+0xd0));
    I(0xd4)=0;
    speed=F(0xb64);
    if(speed==0.0f) speed=1.5f;
    if(!(measure_maximum_context_planar_distance(0)<15.0f)) {
        control=arg0+0x1360;
        if((-1)<*(s16 *)(arg0+0x13a4)) {

            if(((Contact *)(control+0x164))[*(s32 *)(control+0x60)].mode!=0) {
                base=D_00431410;
                push_vu_register_state(D_003F0800);
                weight=(f32)((Contact *)(control+0x164))[*(s32 *)(control+0x60)].frame/30.0f;
                weight=(1.0f<weight)?1.0f:weight;
                if(((Contact *)(control+0x164))[*(s32 *)(control+0x60)].mode==-1) {
                    rotate_vu_matrix_yz_basis(3.1415927f*(2.0f*(30.0f*weight))/360.0f);
                } else {
                    s32 low;
                    if((F(0x44)-*(f32 *)(*(u8 **)(arg0+0xbb4)+0xc)-F(0x1844))<=0.0f) low=1;
                    else low=0;
                    if(!low) rotate_vu_matrix_yz_basis(3.1415927f*(2.0f*(-30.0f*weight))/360.0f);
                }
                dst=&rotated;
                src=&base;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1,0(src)
                    vmulax.xyzw acc,vf28,vf1x
                    vmadday.xyzw acc,vf29,vf1y
                    vmaddz.xyz vf1,vf30,vf1z
                    sqc2 vf1,0(dst)
                }
                pop_vu_register_states(1);
                normalize_vector3_in_place((f32 *)(arg0+0xd0));
                build_half_angle_quaternion(quaternion.f,base.f,(f32 *)(arg0+0xd0));
                apply_quaternion_sandwich_with_optional_offset((f32 *)(arg0+0xd0),rotated.f,quaternion.f,0);
            }
        }
    }
    F(0xd0)*=0.4f;
    F(0xd8)*=0.4f;
    scale_normalize_xyz_copy_and_return_length(speed*elapsed,(f32 *)(arg0+0xd0),(f32 *)(arg0+0xd0));
    dst=(Vec *)(arg0+0x40);
    src=(Vec *)(arg0+0xd0);
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1,0(dst)
        lqc2 vf2,0(src)
        vsub.xyz vf1,vf1,vf2
        sqc2 vf1,0(dst)
    }
    apply_character_animation_constraint_transform(arg0,-1);
    update_character_contact_query_state(arg0,0);
    if(*(s8 *)(arg0+0x1ff9)==0) F(0x44)=F(0x1844);
    F(0x17bc)=0.1f;
}




