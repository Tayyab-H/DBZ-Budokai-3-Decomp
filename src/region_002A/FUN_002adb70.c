#include "m2c_prelude.h"
M2C_UNK FUN_0012fbb0();
M2C_UNK build_transform_scene_matrix_vectors();
M2C_UNK copy_global_render_float_quad();
M2C_UNK initialize_identity_matrix();
M2C_UNK pop_vu_register_states();
M2C_UNK process_transform_matrix_descriptor();
M2C_UNK push_vu_register_state();
M2C_UNK set_render_context_mode();
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_context_slot();
M2C_UNK update_render_state_words();
M2C_UNK write_render_scaled_basis();
extern f32 D_003F0930[], D_003F0934[], D_003F0938[], D_003F093C[];
extern M2C_UNK D_004700E0;
extern s32 D_00470238;
extern u8 D_005ABA80[], D_005BCE60[], D_005BCEA0[], D_005BCED0[];
s32 FUN_002adb70(u8 *arg0, u8 *arg1)
{
    f32 vec[5];
    u8 *p;
    s32 i;
    u8 *matrix;
    s8 mode;
    p = D_005ABA80 + **(s32 **)arg0 * 0x8380 + *(s8 *)(arg0 + 0x28) * 0x20E0;
    if (*(s32 *)p == 0 && *(s32 *)(p + 4) == 0) {
        *(void **)arg1 = &D_004700E0;
        *(s32 *)(arg1 + 4) = 0;
        return 5;
    }
    if (*(s32 *)(p + 0x38) == 0) return 0;
    if (*(s8 *)(p + 0x20A1)) FUN_0012fbb0();
    push_vu_register_state(0);
    initialize_identity_matrix(0);
    if (*(f32 *)(p + 0x2094) != 0.0f) {
        vec[0] = *D_003F0930;
        vec[1] = *D_003F0934;
        vec[2] = *D_003F0938;
        vec[3] = *D_003F093C;
        vec[4] = *(f32 *)(p + 0x2094);
        build_transform_scene_matrix_vectors(D_005BCE60, vec, 0);
        set_render_context_mode(1);
        write_render_scaled_basis(D_005BCE60, D_005BCEA0, D_005BCED0);
        matrix = D_005BCE60;
        i = 0;
        do {
            update_render_context_slot(i, 1, matrix, matrix + 0x40);
            i++;
            matrix += 0x10;
        } while (i < 4);
    }
    mode = *(s8 *)(p + 0x20A3);
    if (mode == 1) {
        update_render_state_words(0x700, 0, 0, 0x200, 0);
        copy_global_render_float_quad(p + 0x20B0);
    } else if (mode == 2) {
        update_render_state_words(0x700, 0, 0, 0x300, 0);
        copy_global_render_float_quad(p + 0x20B0);
    }
    D_00470238 = *(s32 *)(p + 0x2098);
    if (*(s32 *)(p + 0x24)) {
        set_resource_translation_context(*(s32 *)(p + 0x24), *(s32 *)(p + 0x209C));
    }
    process_transform_matrix_descriptor(*(s32 *)(p + 0x38));
    if (*(s8 *)(p + 0x20A3)) update_render_state_words(0, 0x700, 0, 0, 0);
    pop_vu_register_states(1);
    return 0;
}
