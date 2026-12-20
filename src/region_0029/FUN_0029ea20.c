/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_disp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern void release_pool_block(void *);
extern u8 *D_004708CC;
extern void func_0022D0E0(s32, s32);
void FUN_0029ea20(void) {
    u8 *s0;
    s32 i;
    s32 j;
    s32 k;
    s32 h;

    s0 = D_004708CC;
    if (*(s32 *)(s0 + 0x4C) != 0) {
        for (i = 0; i < *(s32 *)(s0 + 0xC); i++) {
            for (j = 0; j < *(s32 *)s0; j++) {
                if (*(s32 *)(i * 0x2C + (s32)(*(u8 ***)(s0 + 0x4C))[j]) >= 0
                    && *(s32 *)(i * 0x2C + (s32)(*(u8 ***)(s0 + 0x4C))[j] + 0x1C) != 0) {
                    func_0022D0E0(*(s32 *)(i * 0x2C + (s32)(*(u8 ***)(s0 + 0x4C))[j] + 0x1C), 1);
                    *(s32 *)(i * 0x2C + (s32)(*(u8 ***)(s0 + 0x4C))[j] + 0x1C) = 0;
                }
            }
        }
        for (i = 0; i < *(s32 *)(s0 + 0xC); i++) {
            for (j = 0; j < *(s32 *)s0; j++) {
                if (*(s32 *)(i * 0x2C + (s32)(*(u8 ***)(s0 + 0x4C))[j] + 4) >= 0) {
                    h = *(s32 *)(*(s32 *)(s0 + 0x58) + i * 0x30 + 0x10);
                    if (h != 0) {
                         
                        if (h != 0) {
                            func_0022D0E0(h, 1);
                            *(s32 *)(*(s32 *)(s0 + 0x58) + i * 0x30 + 0x10) = 0;
                            break;
                        }
                    }
                }
            }
        }
        if (*(s32 *)(s0 + 0x58) != 0) {
            release_pool_block(*(void **)(s0 + 0x58));
            *(s32 *)(s0 + 0x58) = 0;
        }
        if (*(s32 *)(s0 + 0x4C) != 0) {
            for (k = 0; k < *(s32 *)s0; k++) {
                if ((*(u8 ***)(s0 + 0x4C))[k] != 0) {
                    release_pool_block((*(u8 ***)(s0 + 0x4C))[k]);
                    (*(u8 ***)(s0 + 0x4C))[k] = 0;
                }
            }
            release_pool_block(*(void **)(s0 + 0x4C));
            *(s32 *)(s0 + 0x4C) = 0;
        }
    }
}
