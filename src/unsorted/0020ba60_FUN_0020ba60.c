#include "m2c_prelude.h"
extern void FUN_0020d5c0(void *output, const void *source, const void *position, s32 mode);
s32 pop_vu_register_states(u32);
void process_transform_matrix_descriptor(const void *);
s32 push_vu_register_state(const void *);
void save_vu_matrix_and_load_optional(const void *);
void scale_active_vu_matrix_xyz_from_scalars(f32, f32, f32);
void set_global_float_quad(f32, f32, f32, f32);
void set_resource_translation_context(u8 *, s32);
void transform_vectors_with_vu_matrix(const f32 [4][4]);
void update_render_state_words(s32, s32, s32, s32, s32);
extern s32 D_00470238;
extern f32 D_00495718[];
extern f32 D_00495758[];

void FUN_0020ba60(u8 *arg0)
{
    f32 sp20[4] __attribute__((aligned(16)));
    f32 temp_f12;
    if (*(s32 *)(arg0 + 0x88)) {
        D_00470238 = 0;
        set_resource_translation_context(*(u8 **)(arg0 + 0x88), *(s32 *)(arg0 + 0x20E4));
    }
    if (*(s32 *)(arg0 + 0x20EC) & 8) {
        update_render_state_words(0x700, 0, 0, 0x200, 0);
        set_global_float_quad(*(f32 *)(arg0 + 0x30), *(f32 *)(arg0 + 0x34), *(f32 *)(arg0 + 0x38), *(f32 *)(arg0 + 0x2128));
    } else {
        update_render_state_words(0x700, 0, 0, 0x300, 0);
        set_global_float_quad(1.0f, 1.0f, 1.0f, *(f32 *)(arg0 + 0x2128));
    }
    if (*(s32 *)(arg0 + 0x20EC) & 0x80) {
        save_vu_matrix_and_load_optional(arg0 + 0x40);
        {
            u8 *vu_ptr0 = (u8 *)sp20;
            /* VU0 macro code */
asm volatile {
sqc2 vf31, 0(vu_ptr0)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
        }
        FUN_0020d5c0(arg0 + 0x40, 0, sp20, 7);
    }
    *D_00495718 = *(f32 *)(arg0 + 0x2120);
    *D_00495758 = *(f32 *)(arg0 + 0x2124);
    push_vu_register_state(0);
    transform_vectors_with_vu_matrix((const f32 (*)[4])(arg0 + 0x40));
    temp_f12 = *(f32 *)(arg0 + 0x2130);
    scale_active_vu_matrix_xyz_from_scalars(temp_f12, temp_f12, temp_f12);
    process_transform_matrix_descriptor(*(const void **)(arg0 + 0x94));
    pop_vu_register_states(1);
    *D_00495718 = 0;
    *D_00495758 = 0;
    update_render_state_words(0, 0x700, 0, 0, 0);
}
