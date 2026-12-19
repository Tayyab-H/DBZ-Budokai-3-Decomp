#include "m2c_prelude.h"

extern s16 D_0046B1CE[];
extern u8 D_004B4B40[];
extern s64 D_004B4B48[];
extern s32 D_004B4B50[];

void FUN_0026daf0(u8 *arg0, s32 arg1)
{
    switch (arg1) {
    case 0x200:
        if (*(s8 *)(arg0 + 0xA4) < 0)
            *(s8 *)(arg0 + 0xA4) = 0;
        break;
    case 0x201:
        if (*(s8 *)(arg0 + 0xA4) < 1)
            *(s8 *)(arg0 + 0xA4) = 1;
        break;
    case 0x202:
        if (*(s8 *)(arg0 + 0xA4) < 2)
            *(s8 *)(arg0 + 0xA4) = 2;
        break;
    case 0x203:
        if (*(s8 *)(arg0 + 0xA4) < 3)
            *(s8 *)(arg0 + 0xA4) = 3;
        break;
    default:
        if (arg1 >= 0x1C9 && arg1 < 0x1EF) {
            *(s64 *)(arg0 + 0xB8) |= (s64)1 << D_0046B1CE[arg1];
            if (arg0 == D_004B4B40)
                *D_004B4B48 |= *(s64 *)(arg0 + 0xB8);
        } else if (arg1 >= 0x205 && arg1 < 0x211) {
            *(s32 *)(arg0 + 0xAC) |= 1 << (arg1 - 0x205);
            if (arg0 == D_004B4B40)
                *D_004B4B50 |= *(s32 *)(arg0 + 0xAC);
        } else if (arg1 == 0x204) {
            *(s32 *)(arg0 + 0xAC) |= 0x800;
            if (arg0 == D_004B4B40)
                *D_004B4B50 |= *(s32 *)(arg0 + 0xAC);
        }
        break;
    }
}
