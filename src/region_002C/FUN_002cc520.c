#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
M2C_UNK register_tcb();
M2C_UNK retire_tcb_records_by_masks();
extern void FUN_002cbf50();
extern void FUN_002cbf60();
extern u8 D_0046EFC8[];
extern u8 D_0046EFD8[];
extern void (*D_004564A0[])(u8 *);
extern u8 *D_00470570;
extern u8 *D_0047091C;

void FUN_002cc520(void)
{
    u8 *p;
    if (D_0047091C) {
        retire_tcb_records_by_masks(0x20, 0x400000, 0);
    }
    if (D_0047091C) {
        memset_001258f8(D_0047091C + 0x20, 0, 0x10);
        register_tcb(FUN_002cbf60, 0, 0x4200, 0x20, 0x400002, D_0046EFC8);
        register_tcb(FUN_002cbf50, 0, 0x3B00, 0x20, 0x400008, D_0046EFD8);
        if (D_0047091C) {
            p = D_0047091C;
            *(s32 *)(p + 8) = 0;
            *(f32 *)(p + 0x1C) = -*(f32 *)(D_00470570 + 0x88F0);
            *(s32 *)(p + 0x18) = 0;
            D_004564A0[*(s32 *)(p + 8)](p);
        }
    }
}
