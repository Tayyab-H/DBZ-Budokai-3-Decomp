#include "m2c_prelude.h"
extern s32 D_004705D8, D_004705DC;
extern u8 D_004B4340[];
extern u8 *D_004B42C0[32];
void FUN_001ea300(void)
{
    s32 i;
    D_004705DC = 0;
    D_004705D8 = 0;
    for (i = 31; i >= 0; i--) {
        D_004B42C0[i] = &D_004B4340[i * 64];
    }
}
