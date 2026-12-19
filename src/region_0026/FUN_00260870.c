#include "m2c_prelude.h"

M2C_UNK FUN_00209c50();
M2C_UNK FUN_00209d20();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK set_descriptor_context_pointer();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_0047079C;
extern M2C_UNK D_0058EE50[];
extern M2C_UNK D_0058EE90[];
extern M2C_UNK D_0058EED0[];
extern M2C_UNK D_0058EF10[];

s32 FUN_00260870(void *arg0, u8 *arg1) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s1;
    s32 temp_s0;

    temp_s0 = *M2C_FIELD(arg1, s32 **, 0x2C) * 4;
    temp_s1 = *(s32 *)((u8 *)D_0058EE50 + temp_s0);
    if (D_0047079C != 0) {
        return 1;
    }
    if (temp_s1 != 0) {
        FUN_00209d20(0);
        D_00470238 = 0;
        temp_a0 = *(s32 *)((u8 *)D_0058EE90 + temp_s0);
        if (temp_a0 != 0) {
            set_resource_translation_context(temp_a0, *(s32 *)((u8 *)D_0058EF10 + temp_s0));
        }
        temp_a0_2 = *(s32 *)((u8 *)D_0058EED0 + temp_s0);
        if (temp_a0_2 != 0) {
            set_descriptor_context_pointer(temp_a0_2);
        }
        dispatch_descriptor_record_phase_callbacks(temp_s1);
        FUN_00209c50();
    }
    return 1;
}
