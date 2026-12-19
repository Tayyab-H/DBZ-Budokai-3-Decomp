#include "m2c_prelude.h"

M2C_UNK allocate_animation_event_subscription();
M2C_UNK memset_001258f8();
M2C_UNK retire_tcb_record();
extern u8 *D_00470570;

void FUN_001d7290(u8 *arg0)
{
    u8 sp30[8];
    struct { u16 type; u8 a; u8 b; } sp3C;
    u8 *temp_s1;
    u8 temp_s0;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    temp_s1 = arg0 + 0x30;
    if (D_00470570 == 0 || *(s32 *)(D_00470570 + 0x88EC) != 0 ||
        !(*(f32 *)(temp_s1 + 8) <= *(f32 *)(temp_s1 + 0xC))) {
        retire_tcb_record();
        return;
    }
    temp_f0 = *(f32 *)(temp_s1 + 8);
    temp_f1 = *(f32 *)(temp_s1 + 0xC);
    temp_f2 = temp_f0 / temp_f1;
    temp_s0 = (u32)((f32)(u32)temp_s1[4] * (1.0f - temp_f2) +
                     (f32)(u32)temp_s1[5] * temp_f2);
    memset_001258f8(sp30, 0, 8);
    if ((temp_s0 & 0xFF) >= 0x80) {
        sp30[0] = ((temp_s0 & 0xFF) - 0x80) | 1;
    }
    sp30[1] = temp_s0;
    sp3C.type = 0x1000;
    sp3C.a = sp30[0];
    sp3C.b = sp30[1];
    allocate_animation_event_subscription(&sp3C, *(s32 *)temp_s1, 0x20, 0x40000000);
    *(f32 *)(temp_s1 + 8) += *(f32 *)(D_00470570 + 0x88F0);
}
