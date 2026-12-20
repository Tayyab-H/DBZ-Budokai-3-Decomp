/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/menu/ess_main.c;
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
extern u8 D_004E0660[];
extern u8 D_0058F680[];
s32 FUN_0026d480(s32 arg0) {
    u8 *var_a3;
    s32 var_a2;
    s32 var_a1;
    s32 var_a0;
    u8 *var_v1;

    var_v1 = D_0058F680 + (arg0 * 0xD680) + 0xD41D;
    var_a3 = (u8 *)D_004E0660;
    var_a2 = 0;
    var_a1 = 0;
    var_a0 = 0;
    do {
        if ((s32) *(u8 *)(var_a3 + 0xD) > 0) {
            var_a1 += 1;
            if (*var_v1 != 0) {
                var_a2 += 1;
            }
        }
        var_a0 += 1;
        var_a3 += 0x28;
        var_v1 += 1;
    } while (var_a0 < 0x253);
    return (s32) (var_a2 * 0x64) / var_a1;
}
