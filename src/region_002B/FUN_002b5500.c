#include "m2c_prelude.h"

extern u8 *D_00470908;
extern u8 D_00492FC0[];

void FUN_002b5500(void)
{
    u8 *dst = D_00470908;
    s32 i = 0;
    u8 *src = D_00492FC0;
    u8 *out = dst;
    *(u16 *)(dst + 0x2C) = 0;
    *(u16 *)(dst + 0x2E) = 0;
    do {
        if (dst[0x58] & (1 << i)) {
            *(u16 *)(dst + 0x2C) |= (u16)(*(u16 *)(src + 0xE) | *(u16 *)(src + 0x6E));
            *(u16 *)(dst + 0x2E) |= (u16)(*(u16 *)(src + 0xC) | *(u16 *)(src + 0x6C));
        }
        {
            u8 *bytes = dst + i;
            i++;
            *(u16 *)(out + 0x30) = *(u16 *)(src + 0xE);
            *(u16 *)(out + 0x34) = *(u16 *)(src + 0x12);
            *(u16 *)(out + 0x38) = *(u16 *)(src + 0x10);
            *(u16 *)(out + 0x3C) = *(u16 *)(src + 0xC);
            *(u16 *)(out + 0x40) = *(u16 *)(src + 0x6E);
            *(u16 *)(out + 0x44) = *(u16 *)(src + 0x72);
            *(u16 *)(out + 0x48) = *(u16 *)(src + 0x70);
            *(u16 *)(out + 0x4C) = *(u16 *)(src + 0x6C);
            *(s8 *)(bytes + 0x50) = *(s8 *)(src + 0x18);
            out += 2;
            *(s8 *)(bytes + 0x52) = *(s8 *)(src + 0x19);
            *(s8 *)(bytes + 0x54) = *(s8 *)(src + 0x1A);
            *(s8 *)(bytes + 0x56) = *(s8 *)(src + 0x1B);
        }
        *(u16 *)(src + 0xC) = 0;
        *(u16 *)(src + 0xE) = 0;
        *(u16 *)(src + 0x10) = 0;
        *(u16 *)(src + 0x12) = 0;
        *(u16 *)(src + 0x6C) = 0;
        *(u16 *)(src + 0x6E) = 0;
        *(u16 *)(src + 0x70) = 0;
        *(u16 *)(src + 0x72) = 0;
        *(s8 *)(src + 0x18) = 0;
        *(s8 *)(src + 0x19) = 0;
        *(s8 *)(src + 0x1A) = 0;
        *(s8 *)(src + 0x1B) = 0;
        src += 0xB8;
    } while (i < 2);
}
