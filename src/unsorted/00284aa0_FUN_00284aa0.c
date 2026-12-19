#include "m2c_prelude.h"
typedef union { s128 align; f32 value[4]; } RenderQuad;
extern const RenderQuad D_004535D0;
extern f32 D_0046FD80;
s32 push_vu_register_state(const void *);
s32 pop_vu_register_states(u32);
void write_render_scaled_basis(void *,void *,void *);
void update_render_context_slot(s32,s32,void *,void *);
void compose_vu_translation_from_three_axes(f32,f32,f32);
void set_resource_translation_context(u8 *,s32);
void apply_render_parameter_pair_if_second_nonzero(u32,f32,f32);
void prepare_resource_transform_matrix(void *);
void process_resource_transform_object(u8 *);
void install_character_transform_resource_context(u8 *);
void update_render_state_words(s32,s32,s32,s32,s32);
s64 update_render_value_pair_a(s32,s64);
s128 copy_global_render_float_quad(s128 *);
void set_global_float_quad(f32,f32,f32,f32);

void FUN_00284aa0(u8 *scene)
{
    s32 i, period;
    u8 *matrix;
    RenderQuad color;
    push_vu_register_state(0);
    write_render_scaled_basis(scene + 0xF0, scene + 0x130, scene + 0x160);
    i = 0;
    matrix = scene + 0xF0;
    do {
        update_render_context_slot(i, 1, matrix, matrix + 0x40);
        ++i;
        matrix += 0x10;
    } while (i < 4);
    compose_vu_translation_from_three_axes(0.0f, 400.0f, -4000.0f);
    set_resource_translation_context(*(u8 **)(scene + 0xC), 0xA800);
    *(f32 *)(*(u8 **)(scene + 0xE4) + 0x424) = *(f32 *)(scene + 0x238);
    apply_render_parameter_pair_if_second_nonzero(*(u32 *)(scene + 0xE4), 0.0f, 1.0f);
    prepare_resource_transform_matrix(*(void **)(scene + 0xE4));
    update_render_state_words(0x20000000,0,0,0x20000000,0);
    update_render_value_pair_a(1, 0x42);
    process_resource_transform_object(*(u8 **)(scene + 0xE4));
    update_render_state_words(0,0x20000000,0,0,0);
    update_render_value_pair_a(1, 0x44);
    D_0046FD80 = 10.0f;
    color = D_004535D0;
    copy_global_render_float_quad(&color.align);
    update_render_state_words(0x13C00720,0,0,0x10400200,0);
    process_resource_transform_object(*(u8 **)(scene + 0xE4));
    set_global_float_quad(1.0f,1.0f,1.0f,1.0f);
    update_render_state_words(0,0x13C00720,0,0,0);
    install_character_transform_resource_context(*(u8 **)(scene + 0xE4));
    pop_vu_register_states(1);
    *(f32 *)(scene + 0x238) += 0.3f;
    period = *(s32 *)(scene + 0x234);
    if (!(*(f32 *)(scene + 0x238) < (f32)period))
        *(f32 *)(scene + 0x238) = (f32)(period % (s32)*(f32 *)(scene + 0x238));
}
