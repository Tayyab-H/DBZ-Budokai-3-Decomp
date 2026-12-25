#include "m2c_prelude.h"

typedef struct {
    f32 projection[2];
    f32 forward_offset;
    f32 projection_distance;
    f32 source[3];
} SceneCameraMode;

extern u8 *D_00470910;
extern f32 D_004703BC;
extern f32 D_0046FD80;
extern u8 D_003F0800[];
extern SceneCameraMode D_00455920[];

extern void FUN_0029dd30(void *, f32);
extern void FUN_002bf850(u8 *);
extern void set_render_source_vector(s32);
extern s32 push_vu_register_state(const void *);
extern void fill_default_view_projection_parameters(f32 *);
extern void FUN_00131d00(void *, s32, f32, f32);
extern void configure_view_projection_state(void *, f32, f32);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern void set_vu_matrix_translation_xyz(f32, f32, f32);
extern s32 FUN_00133d10(s32);
extern void mask_and_set_render_feature_flags(s32, s32);
extern void FUN_0029db00(u8 *, f32);
extern void FUN_002bf610(void);
extern s32 pop_vu_register_states(u32);
extern void FUN_002bf520(void);

void FUN_002bb490(void)
{
    const SceneCameraMode *camera;
    union { u128 align[6]; f32 words[24]; } projection;
    f32 source[4];
    u8 *scene;

    FUN_0029dd30(*(void **)(D_00470910 + 0x25C), D_004703BC);
    FUN_002bf850(D_00470910);
    camera = &D_00455920[*(s32 *)(D_00470910 + 0x28C)];
    {
        f32 x, y, z;
        z = camera->source[2];
        y = camera->source[1];
        x = camera->source[0];
        source[0] = x;
        source[3] = 1.0f;
        source[1] = y;
        source[2] = z;
    }
    set_render_source_vector((s32)source);
    D_0046FD80 = camera->projection_distance;
    push_vu_register_state(D_003F0800);
    fill_default_view_projection_parameters(projection.words);
    FUN_00131d00(projection.words, 0, camera->projection[0], camera->projection[1]);
    configure_view_projection_state(projection.words, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(0);
    scene = D_00470910;
    if (*(s32 *)(scene + 0x28C) != 0x22 || *(s32 *)(scene + 0x294) != 0) {
        set_vu_matrix_translation_xyz(0.0f, 0.0f, camera->forward_offset);
    } else {
        set_vu_matrix_translation_xyz(0.0f, 0.0f, -32.0f);
    }
    FUN_00133d10(0);
    mask_and_set_render_feature_flags(-1, 4);
    FUN_0029db00(*(void **)(D_00470910 + 0x25C), 1.0f);
    FUN_002bf610();
    pop_vu_register_states(1);
    FUN_002bf520();
}
