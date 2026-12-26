#include "m2c_prelude.h"
typedef struct tcb_record MenuTask;
typedef void (*MenuCallback)(MenuTask *);
typedef struct ViewTransformRecord { f32 source[4],operand[4],orientation[4],angle,fov;u32 flags,last; } ViewTransformRecord;
typedef struct ProjectionScaleOutput { u8 pad[0x3c];f32 vertical_scale; } ProjectionScaleOutput;
typedef union {f32 parameters[24];ProjectionScaleOutput scale;} CameraProjectionParameters;
extern s32 FUN_00143d60(s32,s32,s32,s32 *);
extern s32 FUN_00143f20(s32,s32,f32);
extern void FUN_00208f70(void *);
extern void FUN_00209e50(s32);
extern void build_and_dispatch_render_records_from_source_graph(void *,s32,f32);
extern void compute_projection_scale_and_apply_view(ProjectionScaleOutput *,ViewTransformRecord *,f32);
extern void configure_view_projection_state(void *,f32,f32);
extern void dispatch_descriptor_record_phase_callbacks(void *);
extern void fill_default_view_projection_parameters(f32 *);
extern void initialize_identity_matrix(void *);
extern void initialize_view_transform_parameters(u32 *);
extern s32 pop_vu_register_states(u32);
extern void prepare_and_render_timeline_record(const void *,f32);
extern s32 push_vu_register_state(const void *);
extern s32 query_render_animation_mask(void *,f32);
extern void queue_zbuf_register_update(s32,s32);
extern void retire_tcb_record(MenuTask *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void set_record_word_0x38_to_minus_one(void *);
extern void set_resource_translation_context(const void *,u32);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern s32 update_render_state_token_pair(s32,u32);
extern u32 D_00470238,D_00470708,D_0047070C;
extern const void *D_00470704;
extern f32 D_004703BC,D_004E0614[];
extern u8 *D_00470820;
extern void FUN_002832e0(MenuTask *);
#define I(p,o) (*(s32 *)((p)+(o)))
#define P(p,o) (*(u8 **)((p)+(o)))
void FUN_00283710(MenuTask *task) {
    ViewTransformRecord view;
    CameraProjectionParameters projection;
    u8 *resources,*track;
    s32 prior,graph,anim;
    u32 translation;
    const void *resource;
    u8 *menu;
    if(I(D_00470820,0x48)<2) return;
    if(I(D_00470820,0x48)==2) I(D_00470820,0x48)=3;
    menu=D_00470820;
    if(I(menu,0x48)==8) {
        set_record_word_0x38_to_minus_one(P(menu,0x44));
        P(D_00470820,0x44)=0;
        retire_tcb_record(task);
        return;
    }
    resources=P(menu,0x30);
    track=menu+0xc4;
    queue_zbuf_register_update(0,1);
    { u32 token_mask=0x30000; prior=update_render_state_token_pair(0,token_mask); }
    graph=1;anim=0x16;
    if(I(D_00470820,0x48)==7) {graph=2;anim=0x1b;}
    translation=I(D_00470820,0x54)+0x500;
    resource=P(D_00470820,0x34);
    D_00470704=resource;
    D_0047070C=translation;
    D_00470708=0;
    set_resource_translation_context(resource,translation);
    D_00470238=0;
    prepare_and_render_timeline_record(P(P(resources,0x1c),anim*4),(f32)I(track,8)*D_004703BC);
    if(query_render_animation_mask(P(P(resources,0x1c),0x5c),(f32)I(track,8)*D_004703BC)==0xff) {
        if(!(*(s16 *)(D_00470820+0x62)&2)) {
            FUN_00143f20(0,0,D_004E0614[0]);
            if(!(D_004E0614[0]<=0.0f)) FUN_00143d60(0,0,1,0);
            *(s16 *)(D_00470820+0x62)|=2;
        }
        initialize_identity_matrix(0);
        initialize_view_transform_parameters((u32 *)&view);
        fill_default_view_projection_parameters(projection.parameters);
        configure_view_projection_state(&projection,0.0f,0.0f);
        save_vu_matrix_and_load_optional(0);
        compute_projection_scale_and_apply_view(&projection.scale,&view,480.0f);
        FUN_00209e50(0);
        transform_four_vectors_with_two_global_matrices(0);
        /* VU0 macro code */
        asm volatile {vmove.xyzw vf28,vf24
                      vmove.xyzw vf29,vf25
                      vmove.xyzw vf30,vf26
                      vmove.xyzw vf31,vf27}
        push_vu_register_state(0);
        initialize_identity_matrix(0);
        FUN_00208f70(P(D_00470820,0x44));
        dispatch_descriptor_record_phase_callbacks(P(D_00470820,0x44));
        pop_vu_register_states(1);
    }
    build_and_dispatch_render_records_from_source_graph(P(P(resources,0x14),graph*4),1,(f32)I(track,8)*D_004703BC);
    I(track,8)++;
    if(query_render_animation_mask(P(P(resources,0x1c),0x60),(f32)I(track,8)*D_004703BC)==0xff) {
        MenuCallback callback=FUN_002832e0;
        u8 *parent=P(D_00470820,0x28);
        *(MenuCallback *)(parent+0x1c)=callback==0?0:callback;
    }
    update_render_state_token_pair(0,prior);
    queue_zbuf_register_update(0,0);
}
