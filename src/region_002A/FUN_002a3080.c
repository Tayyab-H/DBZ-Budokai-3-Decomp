/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/story/evt_scrp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef MENU_MENU_H
#define MENU_MENU_H
#endif
extern u32 func_0012EAE0(s32);
s32 FUN_002a3080(s32 *a0, u8 *a1) {
    s32 s1;
    s32 s0;
    s32 *args;
    u32 r;
    s32 m;

    args = *(s32 **)(a1 + 0x2C);
    s1 = args[1];
    s0 = args[0];
    r = func_0012EAE0(0x20) & 0x7FFFFFFF;
    m = (s32)(r % (u32)(s0 - s1));
    m += s1;
    *(s32 *)a1 = m;
    return 1;
}
