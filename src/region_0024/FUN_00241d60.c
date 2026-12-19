#include "m2c_prelude.h"

u8 *FUN_00240f40(s32, s32);
extern s32 D_0046FE44;
extern s32 D_00470570;
extern s32 D_00452100[];

void FUN_00241d60(s32 arg0)
{
    s32 base;
    u8 *obj;
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u8 *p3;
    s32 i;
    s32 *table;
    u8 *walk;
    s32 value;
    base = D_00470570 + arg0 * 0x2020 + 0x830;
    obj = (u8 *)(D_0046FE44 + (arg0 << 7));
    p0 = FUN_00240f40(arg0, 0);
    p1 = FUN_00240f40(arg0, 1);
    p2 = FUN_00240f40(arg0, 2);
    p3 = FUN_00240f40(arg0, 3);
    *(s32 *)(obj + 0x20) = base + 0x650;
    *(s32 *)(p3 + 0x6c) = base + 0x650;
    *(s32 *)(p2 + 0x6c) = base + 0x650;
    *(s32 *)(p1 + 0x6c) = base + 0x650;
    *(s32 *)(p0 + 0x6c) = base + 0x650;
    *(s32 *)(p3 + 0x70) = 5;
    *(s32 *)(p2 + 0x70) = 5;
    *(s32 *)(p1 + 0x70) = 5;
    *(s32 *)(p0 + 0x70) = 5;
    i = 0;
    if (i < *(s32 *)(p0 + 0x70)) {
        table = D_00452100;
        walk = p0;
        do {
            value = base + table[0] * 16 + 0x650;
            i++;
            *(s32 *)(p3 + 0x74) = value;
            *(s32 *)(p2 + 0x74) = value;
            *(s32 *)(p1 + 0x74) = value;
            *(s32 *)(walk + 0x74) = value;
            value = base + table[1] * 16 + 0x650;
            table += 2;
            *(s32 *)(p3 + 0x94) = value;
            *(s32 *)(p2 + 0x94) = value;
            p3 += 4;
            *(s32 *)(p1 + 0x94) = value;
            p2 += 4;
            *(s32 *)(walk + 0x94) = value;
            p1 += 4;
            walk += 4;
        } while (i < *(s32 *)(p0 + 0x70));
    }
}
