#include "common.h"
typedef union {u128 aligned;f32 v[4];u32 w[4];} Vec;
typedef struct {u8 pad[0x30];s32 a,b,c;u8 tail[4];} MotionEntry;
typedef struct {s32 selector;u32 pad;f32 time;f32 previous;MotionEntry *entries;} MotionControl;
typedef struct {u8 pad[0x418];s32 count;MotionControl control;} Motion;
extern const Vec D_00453DE0[];
extern const u8 D_003F0800[];
extern Motion *D_005AA60C[];
extern s32 D_005AA610[];
extern f32 D_005AA614[],D_005AA618[],D_005AA61C[];
extern f32 D_005AA648[],D_005AA64C[],D_005AA650[],D_005AA654[],D_005AA658[],D_005AA65C[],D_005AA660[];
extern f32 D_004703BC;
extern u8 D_005AA550[],D_005AA6F0[],D_005AA6B0[];
extern u8 *D_005AA608[];
extern void fill_default_view_projection_parameters(f32 *);
extern void configure_view_projection_state(void *,f32,f32);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern void update_motion_parameter_sets(Motion *,s32);
extern void apply_motion_object_blend(Motion *,f32,f32);
extern void install_character_transform_resource_context(Motion *);
extern void normalize_vector3_in_place(void *);
extern void build_half_angle_quaternion(void *,const void *,const void *);
extern void FUN_00291e30(void);
extern void FUN_002bf970(void *);
extern void FUN_002beee0(void *);
extern void FUN_00290d00(void);
extern void push_vu_register_state(void *);
extern void FUN_00290bb0(void);
extern void FUN_002bf520(void);
extern void pop_vu_register_states(s32);
extern void apply_quaternion_transform_to_vu_matrix(const void *,s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void FUN_00133d10(s32);
extern void prepare_and_draw_character_components(void *,s32);
extern void FUN_002bf610(void);
void FUN_00293600(void)
{
    Vec direction,position,basis,quat;
    f32 view[24] __attribute__((aligned(16)));
    Motion *motion;
    s32 selector;
    MotionControl *control;
    s32 i;
    f32 ratio,t,accel,base,bound;
    basis=D_00453DE0[0];
    fill_default_view_projection_parameters(view);
    configure_view_projection_state(view,0.0f,0.0f);
    transform_four_vectors_with_two_global_matrices(D_003F0800);
    selector=D_005AA610[0];
    motion=D_005AA60C[0];
    control=&motion->control;
    if(control->selector!=selector) {
        i=0;
        goto control_test;
control_body: {
            s32 entry_index=i++;
            control->entries[entry_index].a=-1;
            control->entries[entry_index].b=-1;
            control->entries[entry_index].c=-1;
        }
control_test:
        if(i<motion->count) goto control_body;
        control->previous=-1.0f;
    }
    control->selector=selector;
    D_005AA60C[0]->control.time=D_005AA618[0];
    update_motion_parameter_sets(D_005AA60C[0],0);
    {f32 delta;
    ratio=D_005AA61C[0];
    delta=D_004703BC;
    if(!(ratio<=delta)) {
        ratio=delta/ratio;
        D_005AA61C[0]-=delta;
    } else {
        ratio=1.0f;
        D_005AA61C[0]=0.0f;
    }}
    apply_motion_object_blend(D_005AA60C[0],0.0f,ratio);
    install_character_transform_resource_context(D_005AA60C[0]);
    {f32 current=D_005AA618[0]+D_004703BC;
    bound=D_005AA614[0]-1.0f;
    D_005AA618[0]=current;
    if(!(current<=bound)) D_005AA618[0]=bound;}
    t=D_005AA648[0];
    position.w[3]=0x3f800000;
    direction.w[3]=0x3f800000;
    {
        f32 ax=D_005AA64C[0],bx=D_005AA650[0];
        f32 ay=D_005AA654[0],by=D_005AA658[0];
        f32 az=D_005AA65C[0],bz=D_005AA660[0];
        position.v[0]=0.25f*((ax*t)*t+bx*t);
        direction.v[0]=bx+(2.0f*ax)*t;
        position.v[1]=0.25f*((ay*t)*t+by*t);
        direction.v[1]=by+(2.0f*ay)*t;
        position.v[2]=0.25f*(-((az*t)*t+bz*t));
        direction.v[2]=-(bz+(2.0f*az)*t);
    }
    normalize_vector3_in_place(&direction);
    build_half_angle_quaternion(&quat,&basis,&direction);
    {f32 current=D_005AA648[0]+D_004703BC;
    D_005AA648[0]=current;
    if(!(current<=120.0f)) D_005AA648[0]=120.0f;}
    FUN_00291e30();
    FUN_002bf970(D_005AA550);
    FUN_002beee0(&position);
    FUN_00290d00();
    push_vu_register_state(D_005AA6F0);
    FUN_00290bb0();
    FUN_002bf520();
    pop_vu_register_states(1);
    push_vu_register_state(D_005AA6B0);
    {
        Vec *p=&position;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(p)
            vmulax.xyzw ACC, vf28, vf1x
            vmadday.xyzw ACC, vf29, vf1y
            vmaddaz.xyzw ACC, vf30, vf1z
            vmaddw.xyzw vf31, vf31, vf0w
        }
    }
    apply_quaternion_transform_to_vu_matrix(&quat,0);
    rotate_loaded_vu_matrix_pair_about_y(0x8000);
    FUN_00133d10(0);
    prepare_and_draw_character_components(D_005AA608[0],1);
    FUN_002bf610();
    pop_vu_register_states(1);
}
