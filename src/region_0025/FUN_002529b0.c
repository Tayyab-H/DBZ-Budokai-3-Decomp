#include "m2c_prelude.h"
M2C_UNK FUN_002525a0();
extern u8 *D_0046FE4C;
extern s32 D_0046FE54;

s32 FUN_002529b0(s32 arg0, u8 *arg1, s32 arg2)
{
    s32 index;
    s32 count;
    s32 offset;
    s32 slot;
    s16 value;
    s32 frame;
    u8 *base;
    u8 *entry;
    index = *(s32 *)(arg1 + 0x1350);
    base = D_0046FE4C + index * 0x480 + 0x10;
    if (*(s32 *)(base + 0x14) == -1) {
        *(s32 *)(base + 0x14) = *(s32 *)(arg1 + 0xB70);
    }
    slot = index * 4;
    count = 0;
    if (0 < *(s32 *)((u8 *)(slot + D_0046FE54) + 8)) {
        offset = 0;
        do {
            entry = *(u8 **)((u8 *)slot + D_0046FE54);
            entry += offset;
            value = *(s16 *)(entry + 0x16);
            if (value != 0) {
                if ((((s64)value << 48) >> 48) != *(s32 *)(arg1 + 0xBA4)) {
                    goto next;
                }
            } else {
                frame = *(s32 *)(arg1 + 0xBA4);
                if (!((*(s16 *)(entry + 0xDC) <= frame) && (*(s16 *)(entry + 0xDE) >= frame))) goto next;
            }
            if (arg0 == *(s16 *)(entry + 0x12) && *(s16 *)(entry + 0x10) != 0xB) {
                FUN_002525a0(arg1, entry, arg2);
            }
next:
            count++;
            offset += 0xF0;
        } while (count < *(s32 *)((u8 *)(slot + D_0046FE54) + 8));
    }
    return 0;
}
