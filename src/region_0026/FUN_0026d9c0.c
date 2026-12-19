#include "m2c_prelude.h"
extern s16 D_0046B1CE[];
void FUN_0026d9c0(u8 *arg0, s32 arg1)
{
    switch (arg1) {
    case 0x200:
        if (*(s8 *)(arg0 + 0xA0) < 0)
            *(s8 *)(arg0 + 0xA0) = 0;
        break;
    case 0x201:
        if (*(s8 *)(arg0 + 0xA0) < 1)
            *(s8 *)(arg0 + 0xA0) = 1;
        break;
    case 0x202:
        if (*(s8 *)(arg0 + 0xA0) < 2)
            *(s8 *)(arg0 + 0xA0) = 2;
        break;
    case 0x203:
        if (*(s8 *)(arg0 + 0xA0) < 3)
            *(s8 *)(arg0 + 0xA0) = 3;
        break;
    default:
        if (arg1 >= 0x1C9 && arg1 < 0x1EF) {
            *(s64 *)(arg0 + 0x90) |= (s64)1 << D_0046B1CE[arg1];
        } else if (arg1 >= 0x205 && arg1 < 0x211) {
            *(u16 *)(arg0 + 0xA4) |= (u16)(1 << (arg1 - 0x205));
        } else if (arg1 == 0x204) {
            *(u16 *)(arg0 + 0xA4) |= 0x800;
        }
        break;
    }
}
