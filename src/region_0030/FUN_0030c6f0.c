#include "m2c_prelude.h"
M2C_UNK FUN_002e8f90();
M2C_UNK FUN_0030bd30();
M2C_UNK memcpy_00125740();
extern s32 D_00470838;
extern s8 D_004B4B41[];
extern s8 D_004B4B59[];
extern u8 D_005C4140[];
void FUN_0030c6f0(u8 *arg0)
{
    s8 mask = 0;
    s32 i = 0;
    s32 *p = &D_00470838;
    s8 old;
    s8 index;
    s16 count;
    s32 j;
    u8 *q;
    do {
        if ((*p & 0x7FFF) == 4) {
            mask |= (s8)(1 << i);
        }
        i++;
        p++;
    } while (i < 2);
    old = *(s8 *)(arg0 + 0xE);
    if (old == -1 || old != mask) {
        *(s8 *)(arg0 + 0xE) = mask;
        index = *(s8 *)(arg0 + 0xB);
        FUN_002e8f90(D_005C4140 + index * 0xB80 + 0x10, *D_004B4B41, *D_004B4B59, index);
        memcpy_00125740(arg0 + 0x208, D_005C4140 + *(s8 *)(arg0 + 0xB) * 0xB80 + 0x6B6, 0x4B0);
        count = 0;
        j = 0;
        q = arg0;
        do {
            if (*(s8 *)(q + 0x208) != 0) {
                count++;
            }
            j++;
            q += 0x28;
        } while (j < 30);
        *(s16 *)(arg0 + 0x10) = count;
        if (*(s16 *)(arg0 + 0x12) >= count) {
            *(s16 *)(arg0 + 0x12) = count - 1;
        }
        if (count == 0) {
            *(s16 *)(arg0 + 0x12) = 0;
        }
        FUN_0030bd30(arg0);
    }
}
