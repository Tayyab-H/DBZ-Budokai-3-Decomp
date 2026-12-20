/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_23A890.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern s32 D_00452130[];
s32 queue_file_read_by_id(s32, s32, s32);
extern u8 *D_0046FE44;
extern u8 *D_0046FE48;
s32 FUN_00244190(u8 *a0) {
    u8 *t = a0;
    s32 i;
    u8 *p;
    s32 off;
    s32 v;
    s32 res;

    *(s32 *)(D_0046FE48 + 0x3C8) = queue_file_read_by_id(0xC, 0, 1);
    res = *(s32 *)(D_0046FE48 + 0x3C8);
    *(s16 *)(D_0046FE44 + 0x102) = 2;
    if (0 < *(s16 *)(D_0046FE44 + 0x102)) {
        i = 0;
        off = 0;
        do {
            p = D_0046FE48 + off;
            v = D_00452130[*(s16 *)(t + 0x20)];
            if (v != -1) {
                *(s32 *)p = queue_file_read_by_id(v, 0, 1);
                res = *(s32 *)p;
            } else {
                res = 0;
            }
            i++;
            t += 0x50;
            off += 0x1A4;
        } while (i < *(s16 *)(D_0046FE44 + 0x102));
    }
    *(s16 *)(D_0046FE44 + 0x100) = 0;
    return res;
}
