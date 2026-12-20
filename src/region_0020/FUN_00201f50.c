/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_1FB760.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern s32 D_00526440[];
extern s32 D_00470668;
extern u8 D_0044B860[];
extern u8 D_0051D9A8[];
s32 FUN_00201f50(u8 *a0) {
    u8 a[0x20];
    u8 *def = *(u8 **)(a0 + 0x14);
    u8 *v1 = *(u8 **)(a0 + 0x20);
    u8 *s3;
    u8 *s2;
    u8 *a2;
    u8 *a1;

    *(f32 *)(v1 + 8) += *(f32 *)D_0051D9A8;
    if (*(f32 *)(def + 0x30) != -1.0f && !(*(f32 *)(v1 + 8) < *(f32 *)(def + 0x30))) {
        return 1;
    }
    s3 = *(u8 **)(a0 + 0x28);
    s2 = a0 + 0x30;
    while (s3 != s2) {
        *(f32 *)(s3 + 0x24) += *(f32 *)(def + 0x38) * *(f32 *)D_0051D9A8;
        while (*(f32 *)(s3 + 0x24) >= 1.0f) {
            *(f32 *)(s3 + 0x24) -= 1.0f;
            if (*(f32 *)(def + 0x34) != -1.0f && (f32)*(s32 *)(s3 + 0x4C) < *(f32 *)(def + 0x34)) {
                *(u8 **)a = *(u8 **)(a0 + 0x10);
                *(u8 **)(a + 4) = s3;
                *(u8 **)(a + 8) = *(u8 **)(s3 + 0x14);
                *(s32 *)(a + 0x18) = 0;
                *(s32 *)(a + 0x1C) = 0;
                *(s32 *)(a + 0x10) = 0;
                *(s32 *)(a + 0x14) = 0;
                a2 = (u8 *)D_00526440[D_00470668];
                D_00470668 += 1;
                if (D_00470668 >= 0x800) {
                    D_00470668 = 0;
                }
                a1 = *(u8 **)(a + 4);
                *(u8 **)(a2 + 4) = *(u8 **)(a1 + 0x48);
                *(u8 **)a2 = **(u8 ***)(a1 + 0x48);
                **(u8 ***)(a1 + 0x48) = a2;
                *(u8 **)(a1 + 0x48) = a2;
                *(s32 *)(a1 + 0x4C) += 1;
                *(u8 **)(a + 0xC) = a2;
                ((void (*)(u8 *))*(void **)(D_0044B860 + *(u16 *)(*(u8 **)(a + 8) + 4) * 16))(a);
            }
        }
        s3 = *(u8 **)s3;
    }
    return 0;
}
