#include "m2c_prelude.h"

extern void FUN_00209c50(void);
extern void FUN_00209d20(s32);
extern void configure_view_projection_state(void *, float, float);
extern void dispatch_descriptor_record_phase_callbacks(s32);
extern void fill_default_view_projection_parameters(void *);
extern void pop_vu_register_states(s32);
extern void push_vu_register_state(void *);
extern void set_resource_translation_context(s32, s32);
extern void transform_four_vectors_with_two_global_matrices(s32);
extern u8 D_003F0800[128];
extern void *D_0047011C;
extern s32 D_00470238;

void FUN_002bde80(void)
{
    float vector[4];
    u8 sp10[0x60];
    u8 *src;
    s32 temp_a0;
    s32 temp_a0_2;
    push_vu_register_state(D_003F0800);
    fill_default_view_projection_parameters(sp10);
    configure_view_projection_state(sp10, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(0);
    vector[0] = -8.0f;
    vector[1] = 1.0f;
    vector[2] = -24.0f;
    vector[3] = 1.0f;
    src = (u8 *)vector;
    /* VU0 macro code */
    asm {
        lqc2 vf1, 0(src)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf31, vf31, vf0w
    }
    FUN_00209d20(0);
    D_00470238 = 0;
    temp_a0 = *(s32 *)((u8 *)D_0047011C + 0xD0);
    if (temp_a0 != 0) {
        set_resource_translation_context(temp_a0, *(s32 *)((u8 *)D_0047011C + 0xD8));
    }
    temp_a0_2 = *(s32 *)((u8 *)D_0047011C + 0x1B4);
    if (temp_a0_2 != 0) {
        dispatch_descriptor_record_phase_callbacks(temp_a0_2);
    }
    pop_vu_register_states(1);
    FUN_00209c50();
}
