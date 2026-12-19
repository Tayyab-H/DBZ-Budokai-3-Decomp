#include "m2c_prelude.h"

void FUN_00241500(s32, s32);
extern s32 D_0046FE44;
extern s32 D_00470570;

void FUN_00241fa0(s32 arg0, s32 arg1)
{
    s32 flags;
    s16 state;
    u8 *temp_s0;
    u8 *temp_t0;
    temp_t0 = (u8 *)(D_00470570 + arg0 * 0x2020 + 0x830);
    temp_s0 = (u8 *)(D_0046FE44 + (arg0 << 7));
    switch (arg1) {
    case 0:
    case 1:
        flags = *(s32 *)(temp_s0 + 0x2C);
        if (!(flags & 2)) {
            if (*(s16 *)(temp_t0 + 0xCAC) == 4) {
                *(s32 *)(temp_s0 + 0x2C) = flags | 2;
                *(s32 *)(temp_s0 + 0x2C) &= ~4;
                return;
            }
            *(s32 *)(temp_s0 + 0x2C) = flags & ~2;
            *(s32 *)(temp_s0 + 0x2C) &= ~4;
            return;
        }
        state = *(s16 *)(temp_t0 + 0xCAC);
        if (state == 4) {
            return;
        }
        if (state == 14) {
            FUN_00241500(arg0, 3);
        }
        *(s32 *)(temp_s0 + 0x2C) &= ~2;
        *(s32 *)(temp_s0 + 0x2C) &= ~4;
        return;
    case 2:
        *(s32 *)(temp_s0 + 0x2C) |= 2;
        *(s32 *)(temp_s0 + 0x2C) |= 4;
        return;
    case 3:
        *(s32 *)(temp_s0 + 0x2C) &= ~2;
        *(s32 *)(temp_s0 + 0x2C) |= 4;
        break;
    }
}
