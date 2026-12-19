#include "m2c_prelude.h"

M2C_UNK FUN_00283bd0();
s32 FUN_00283bf0();
M2C_UNK FUN_00283c20();
M2C_UNK FUN_00283d00();
M2C_UNK FUN_002e3f80();
s32 queue_file_read_by_id();
s32 register_tcb(void (*)(void), s32, s32, s32, s32, void *);
M2C_UNK retire_tcb_record();
extern u8 *D_004708D0;
extern void FUN_002a7f70(void);
extern u8 D_0046EA78[];

void FUN_002a1c20(void)
{
    s32 temp_s1;
    s32 offset;
    u16 temp_a0;
    u8 *temp_s0;
    u8 *temp_s0_2;
    temp_s0 = D_004708D0;
    if (*(s32 *)(temp_s0 + 0xFC) >= *(s32 *)(temp_s0 + 0xF8) && FUN_00283bf0() >= 8) {
        FUN_00283c20();
        retire_tcb_record(*(s32 *)(temp_s0 + 8));
        *(s32 *)(temp_s0 + 8) = 0;
        temp_s0_2 = D_004708D0;
        *(s32 *)(temp_s0_2 + 0x14) = 0x40000002;
        temp_a0 = (u16)*(s32 *)(temp_s0_2 + 0x14);
        switch (temp_a0) {
        case 0:
        case 2:
        case 4:
            FUN_002e3f80(0x3000, 0);
        case 1:
        case 5:
            *(s32 *)(temp_s0_2 + 0x6C) = queue_file_read_by_id(0x107D5, 0, 0);
            *(s32 *)(temp_s0_2 + 0x70) = queue_file_read_by_id(0x107D6, 0, 0);
            *(s32 *)(temp_s0_2 + 8) = register_tcb(FUN_002a7f70, 0, 0xB000, 0x4000, 0, D_0046EA78);
            break;
        }
        *(s32 *)(temp_s0_2 + 0x98) = 0;
    } else if (FUN_00283bf0() >= 8) {
        offset = *(s32 *)(temp_s0 + 0xFC) * 4;
        offset += (s32)temp_s0;
        temp_s1 = *(s32 *)(offset + 0x100);
        FUN_00283c20();
        FUN_00283d00(0x9500, temp_s1, 1, 0x11403000);
        offset = *(s32 *)(temp_s0 + 0xFC) * 4;
        offset += (s32)temp_s0;
        FUN_00283bd0(*(s32 *)(offset + 0x110));
        *(s32 *)(temp_s0 + 0xFC) = *(s32 *)(temp_s0 + 0xFC) + 1;
        return;
    }
}
