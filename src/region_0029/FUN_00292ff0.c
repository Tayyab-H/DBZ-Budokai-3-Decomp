#include "m2c_prelude.h"
typedef union { s128 q; f32 f[4]; } MotionVec;
typedef union { s128 q[6]; f32 f[24]; } MotionProjection;
typedef struct { u8 pad[0x30]; s32 key[3]; u8 pad3c[4]; } MotionParam;
typedef struct { s32 id; u8 pad4[4]; f32 time; f32 phase; MotionParam *params; } MotionState;
typedef struct { u8 pad[0x418]; s32 count; MotionState state; } MotionObject;
extern MotionObject *D_005AA60C[];
extern u8 *D_005AA604[];
extern u8 *D_005AA608[];
extern s32 D_005AA610[];
extern f32 D_005AA614[],D_005AA618[],D_005AA61C[],D_004703BC;
extern s32 D_005AA620[];
extern u8 *D_005AA638[];
extern u8 D_003F0800[], D_005AA6F0[], D_005AA6B0[];
extern void fill_default_view_projection_parameters(f32 *);
extern void configure_view_projection_state(void *,f32,f32);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern void update_motion_parameter_sets(void *,s32);
extern void apply_motion_object_blend(void *,f32,f32);
extern void install_character_transform_resource_context(void *);
extern f32 length_xyz(const f32 *);
extern void FUN_00291e30(void);
extern void FUN_00290d00(void);
extern void FUN_00290bb0(void);
extern s32 push_vu_register_state(void *);
extern s32 pop_vu_register_states(u32);
extern void compose_vu_translation_from_three_axes(f32,f32,f32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void FUN_0013b750(s32);
extern void FUN_00133d10(s32);
extern void prepare_and_draw_character_components(void *,s32);

void FUN_00292ff0(void)
{
    MotionVec difference;
    MotionProjection projection;
    MotionObject *object;
    s32 requested;
    MotionState *state;
    s32 i;
    f32 blend;
    f32 distance;
    fill_default_view_projection_parameters(projection.f);
    configure_view_projection_state(projection.f,0.0f,0.0f);
    transform_four_vectors_with_two_global_matrices(D_003F0800);
    requested=D_005AA610[0];
    object=D_005AA60C[0];
    state=&object->state;
    if(state->id!=requested) {
        i=0;
        goto control_test;
control_body: {
            s32 entry_index=i++;
            state->params[entry_index].key[0]=-1;
            state->params[entry_index].key[1]=-1;
            state->params[entry_index].key[2]=-1;
        }
control_test:
        if(i<object->count) goto control_body;
        state->phase=-1.0f;
    }
    state->id=requested;
    (*D_005AA60C)->state.time=(*D_005AA618);
    update_motion_parameter_sets((*D_005AA60C),0);
    {
        f32 delta;
        blend=D_005AA61C[0];
        delta=D_004703BC;
        if (!(blend<=delta)) {
            blend=delta/blend;
            D_005AA61C[0] -= delta;
        } else {
            blend=1.0f;
            D_005AA61C[0]=0.0f;
        }
    }
    apply_motion_object_blend((*D_005AA60C),0.0f,blend);
    install_character_transform_resource_context((*D_005AA60C));
    {
        f32 time=(*D_005AA618)+D_004703BC;
        f32 limit=(*D_005AA614)-1.0f;
        (*D_005AA618)=time;
        if (!(time<=limit)) (*D_005AA618)=limit;
    }
    {
        MotionVec *b=(MotionVec *)((*D_005AA604)+0x11C0);
        MotionVec *out=&difference;
        MotionVec *a=(MotionVec *)((*D_005AA638)+0x10);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(a)
            lqc2 vf2,0(b)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(out)
        }
    }
    difference.f[1]=0.0f;
    distance=length_xyz(difference.f);
    distance *= (*D_005AA618)/(*D_005AA614);
    distance *= 0.25f;
    FUN_00291e30();
    FUN_00290d00();
    push_vu_register_state(D_005AA6F0);
    FUN_00290bb0();
    pop_vu_register_states(1);
    push_vu_register_state(D_005AA6B0);
    compose_vu_translation_from_three_axes(0.0f,0.0f,-distance);
    rotate_loaded_vu_matrix_pair_about_y(0x8000);
    FUN_0013b750((*D_005AA620));
    FUN_00133d10(0);
    prepare_and_draw_character_components((*D_005AA608),1);
    pop_vu_register_states(1);
}
