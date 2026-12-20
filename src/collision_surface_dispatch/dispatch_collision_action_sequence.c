/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_1FB760.c;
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
extern u8 D_0051CCE0[];
extern s16 D_0051CD30[];
extern void func_001F9CD0(s32, s32, u8 *, u8 *, s32);
extern void func_001F9BB0(s32, s32);
extern void func_001F9B60(s32, s32, u8 *);
void dispatch_collision_action_sequence(u8 *o, s32 f, s32 flags) {
    s32 off;
    s32 s3;
    s32 i;
    s32 m;
    s32 d;
    u8 *e;
    s16 *cnt;
    u8 *bg;

    switch (*(s32 *)(o + 0x28)) {
    case 0:
        off = 0;
        break;
    case 0xD:
        off = 0x10;
        break;
    case 0xC:
        off = 0x20;
        break;
    case 0xF:
        off = 0x30;
        break;
    case 0xE:
        off = 0x40;
        break;
    default:
        return;
    }

    s3 = *(s32 *)(*(u8 **)(o + 0x24) + 0x1350);
    i = 0;
    if (0 < D_0051CD30[s3]) {
        bg = D_0051CCE0;
        e = bg + s3 * 16;
        cnt = (s16 *)(bg + s3 * 2 + 0x50);
        do {
            m = *(s16 *)(e + 0x58) % 1000;
            if (m >= 0) {
                d = m - off;
                if (d < 0 || d >= 0x10) {
                    goto next;
                }
                if (f) {
                    flags |= 4;
                }
                flags |= 1;
                func_001F9CD0(s3, d, o, o + 0x10, flags);
            } else {
                d = off - *(s16 *)(e + 0x58);
                if (d < 0 || d >= 0x10) {
                    goto next;
                }
                func_001F9BB0(s3, d);
            }
            if (*(s16 *)(e + 0x58) > 1000) {
                d = *(s16 *)(e + 0x58) / 1000;
            } else {
                d = m - off;
            }
            if (d >= 0) {
                func_001F9B60(s3, d, o);
            }
next:
            e += 2;
            i++;
        } while (i < *cnt);
    }
    d = *(s16 *)(o + 0x2C) - off;
    if (d >= 0 && d < 0x10) {
        func_001F9CD0(s3, d, o, o + 0x10, 0);
    }
}
