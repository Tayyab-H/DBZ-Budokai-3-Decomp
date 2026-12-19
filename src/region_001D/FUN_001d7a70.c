#include "m2c_prelude.h"

extern s16 D_00447450[][12][4];

void FUN_001d7a70(u8 *arg0)
{
    u8 *temp_a1;
    temp_a1 = *(u8 **)(arg0 + 0x1CF8);
    *(s8 *)(arg0 + 0x1d04) = D_00447450[*(s16 *)(temp_a1 + 0xd6)][*(s16 *)(temp_a1 + 0xd8)][0];
    *(s8 *)(arg0 + 0x1d05) = D_00447450[*(s16 *)(temp_a1 + 0xea)][*(s16 *)(temp_a1 + 0xec)][0];
    *(s8 *)(arg0 + 0x1d06) = D_00447450[*(s16 *)(temp_a1 + 0xfe)][*(s16 *)(temp_a1 + 0x100)][0];
    *(s8 *)(arg0 + 0x1d07) = D_00447450[*(s16 *)(temp_a1 + 0x112)][*(s16 *)(temp_a1 + 0x114)][0];
    *(s8 *)(arg0 + 0x1d08) = D_00447450[*(s16 *)(temp_a1 + 0x126)][*(s16 *)(temp_a1 + 0x128)][0];
    *(s8 *)(arg0 + 0x1d09) = D_00447450[*(s16 *)(temp_a1 + 0x13a)][*(s16 *)(temp_a1 + 0x13c)][0];
    *(s8 *)(arg0 + 0x1d0a) = D_00447450[*(s16 *)(temp_a1 + 0x14e)][*(s16 *)(temp_a1 + 0x150)][0];
    *(s8 *)(arg0 + 0x1d0b) = D_00447450[*(s16 *)(temp_a1 + 0x162)][*(s16 *)(temp_a1 + 0x164)][0];
}
