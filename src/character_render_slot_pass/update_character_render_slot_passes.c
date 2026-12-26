#include "m2c_prelude.h"
extern u8 *D_00470570;
extern f32 D_0046FD80,D_00470568;
extern void FUN_0013dfe0(s32);
extern void copy_global_render_float_quad(const void *);
extern const u32 *get_render_float_quad_source(void);
extern u64 get_shared_render_control_value(void);
extern void pop_vu_register_states(s32);
extern void push_vu_register_state(const void *);
extern f32 scale_angle_by_distance(const f32 *,const f32 *,f32);
extern void set_global_float_quad(f32,f32,f32,f32);
extern void set_resource_translation_context(const void *,s32);
extern void transform_vectors_with_vu_matrix(const void *);
extern void update_render_state_words(s32,s32,s32,s32,s32);
extern u64 update_render_value_pair_a(u32,u64);
void update_character_render_slot_passes(u8 *actor)
{
    s32 joint; u8 *render_actor; s32 pass; s32 enabled=*(s8 *)(actor+0xcc3); u8 *scene=D_00470570;
    if(enabled!=0) {
        pass=0; if(pass<*(s32 *)(scene+0x88d8)) {
            do {
                switch(pass) {
                case 0:
                    { s32 n=*(s8 *)(actor+0x201e);
                      if(n>0) { joint=n-1;render_actor=actor; }
                      else render_actor=0; }
                    break;
                case 1:
                    render_actor=*(u8 **)(actor+0x1354);
                    { s32 n=*(s8 *)(render_actor+0x201e);
                      if(n<0) joint=-1-n;else render_actor=0; }
                    break;
                }
                if(render_actor) {
                    s32 draw;
                    u64 control;
                    u8 *source,*table,*mesh,*matrix,*bank,*view;
                    s16 *indices;
                    s32 selector;
                    f32 depth;
                    push_vu_register_state(render_actor);
                    source=*(u8 **)(actor+0xb88);
                    indices=*(s16 **)(render_actor+0xb8c);
                    mesh=*(u8 **)(render_actor+0xb88);
                    selector=*(s8 *)(actor+0xcc3);
                    table=*(u8 **)(*(u8 **)source);
                    matrix=*(u8 **)(mesh+0x408)+indices[joint]*64;
                    bank=*(u8 **)(*(u8 **)(table+0x14)+selector*32+4);
                    draw=*(s32 *)(bank+8);
                    transform_vectors_with_vu_matrix(matrix);
                    bank=*(u8 **)(actor+0xb80);
                    set_resource_translation_context(*(u8 **)(bank+0x5c),*(s32 *)(bank+0x60));
                    D_00470568=*(f32 *)(actor+0xc50);
                    control=*(u64 *)(actor+0xc48);
                    if(!control) control=get_shared_render_control_value();
                    update_render_state_words(0x20000000,0,0,0x20000000,0);
                    update_render_value_pair_a(1,control);
                    FUN_0013dfe0(draw);
                    update_render_state_words(0,0x20000000,0,0,0);
                    update_render_value_pair_a(1,0x44);
                    D_00470568=0.0f;
                    update_render_state_words(0,0x20000000,0,0,0);
                    update_render_value_pair_a(1,0x44);
                    view=*(u8 **)(scene+0x264);
                    if(view) depth=scale_angle_by_distance((f32 *)(render_actor+joint*16+0x650),(f32 *)view,*(f32 *)(view+0x34));
                    else depth=D_0046FD80;
                    D_0046FD80=depth;
                    copy_global_render_float_quad(get_render_float_quad_source());
                    update_render_state_words(0x13c00720,0,0,0x10400200,0);
                    FUN_0013dfe0(draw);
                    { f32 one=1.0f;set_global_float_quad(one,one,one,one); }
                    update_render_state_words(0,0x13c00720,0,0,0);
                    pop_vu_register_states(1);
                }
                pass++;
            } while(pass<*(s32 *)(scene+0x88d8));
        }
    }
}



