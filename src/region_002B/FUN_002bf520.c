#include "m2c_prelude.h"

M2C_UNK FUN_00209e50();
M2C_UNK FUN_002bde80();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK queue_zbuf_register_update();
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_state_token_pair();
extern s32 D_0046FD18;
extern u8 *D_0046FE44;
extern u8 *D_0047011C;
extern s32 D_00470238;

void FUN_002bf520(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s0;
    s64 temp_v1;

    if (M2C_FIELD(D_0046FE44, s16 *, 0x100) == 1) {
        temp_s0 = D_0046FD18;
        queue_zbuf_register_update(2, 1);
        temp_v1 = M2C_FIELD(D_0047011C, s32 *, 0x1BC);
        if (temp_v1 & 1) {
            FUN_002bde80();
        } else if (temp_v1 & 2) {
            D_00470238 = 0;
            temp_a0 = M2C_FIELD(D_0047011C, s32 *, 0xD0);
            if (temp_a0 != 0) {
                set_resource_translation_context(temp_a0, M2C_FIELD(D_0047011C, s32 *, 0xD8));
            }
            push_vu_register_state(0);
            {  /* VU0 macro code */
                u8 *vu_ptr0 = (u8 *)(D_0047011C + 0x20);
                asm {
                    lqc2 vf1, 0(vu_ptr0)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddaz.xyzw acc, vf30, vf1z
                    vmaddw.xyzw vf31, vf31, vf0w
                }
            }
            FUN_00209e50(0);
            temp_a0_2 = M2C_FIELD(D_0047011C, s32 *, 0x1B8);
            if (temp_a0_2 != 0) {
                dispatch_descriptor_record_phase_callbacks(temp_a0_2);
            }
            pop_vu_register_states(1);
        }
        queue_zbuf_register_update(2, 0);
        update_render_state_token_pair(0, temp_s0);
    }
}
