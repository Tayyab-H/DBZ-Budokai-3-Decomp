#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
u8 *register_tcb(void (*)(), void (*)(), s32, s32, s32, void *);
extern s32 D_00470570;
extern M2C_UNK D_00470580;
extern u8 D_004692C0[];
extern void clear_screen_vibration_controller();
extern void update_screen_vibration_controller();

s32 configure_screen_vibration_controller(u8 **arg0, u8 *arg1)
{
    s32 temp_s5;
    s32 temp_s4;
    s32 temp_s3;
    s32 temp_s2;
    s32 temp_s1;
    s32 temp_s7;
    s32 temp_v1_2;
    u8 **temp_s6;
    u8 *temp_s0;
    u8 *temp_s6_2;
    s32 *temp_v1;
    u8 *var_v0;

    temp_v1 = *(s32 **)(arg1 + 0x2C);
    temp_s5 = temp_v1[0];
    temp_s4 = temp_v1[1];
    temp_s3 = temp_v1[2];
    temp_s2 = temp_v1[3];
    temp_s7 = temp_v1[4];
    temp_s1 = temp_v1[5];
    temp_v1_2 = temp_s1 * 4;
    temp_s0 = *((u8 **)(((s8 *)(temp_v1_2 + D_00470570)) + 0x8934));
    if (-1 >= *(s16 *)(temp_s0 + 0x13A4)) {
        return 1;
    }
    temp_s6 = (u8 **)((u8 *)&D_00470580 + temp_v1_2);
    var_v0 = *temp_s6;
    if ((s32)var_v0 != 0) {
        var_v0 = *temp_s6;
    } else {
        var_v0 = register_tcb(update_screen_vibration_controller, clear_screen_vibration_controller, 0x5380, *(s32 *)(*arg0 + 0x14), *(s32 *)(*arg0 + 0x18), D_004692C0);
        *temp_s6 = var_v0;
    }
    temp_s6_2 = var_v0 + 0x30;
    memset_001258f8(temp_s6_2, 0, 0x14);
    *(s32 *)(temp_s6_2 + 0) = temp_s1;
    *(s32 *)(temp_s6_2 + 4) = *(s16 *)(temp_s0 + 0x13A4);
    *(s32 *)(temp_s6_2 + 0xC) = 0;
    *(f32 *)(temp_s6_2 + 0x10) = (f32)temp_s3;
    *(s8 *)(temp_s6_2 + 8) = temp_s7;
    *(s8 *)(temp_s6_2 + 9) = temp_s2;
    *(s8 *)(temp_s6_2 + 0xA) = temp_s4;
    *(s8 *)(temp_s6_2 + 0xB) = temp_s5;
    return 1;
}
