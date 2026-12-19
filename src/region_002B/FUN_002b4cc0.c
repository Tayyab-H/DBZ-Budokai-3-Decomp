#include "m2c_prelude.h"

extern void *memcpy_00125740(void *, const void *, u32);
extern u8 *D_00470900;

void FUN_002b4cc0(s32 arg0, s32 *arg1)
{
    s32 buffer[8];
    u8 *base;
    s32 i;
    s32 j;
    s32 *entry;
    u8 *scan;
    base = D_00470900 + (arg0 >> 1) * 0x1C8 + 0x48;
    memcpy_00125740(buffer, base + 0xB8, 0x20);
    i = 0;
    if (i < buffer[0]) {
        entry = buffer;
        do {
            j = 0;
            scan = base;
            do {
                if (*(s32 *)(scan + 0x2C) == entry[1]) {
                    entry[1] += 0x1000;
                }
                j++;
                scan += 4;
            } while (j < 7);
            i++;
            entry++;
        } while (i < buffer[0]);
    }
    memcpy_00125740(arg1, buffer, 0x20);
}
