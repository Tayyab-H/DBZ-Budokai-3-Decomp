/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_disp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern void release_file_request(void *, s32);
extern void dispatch_registered_resource_format(s32);
extern s32 initialize_resource_descriptor(s32, s32);
extern u8 *create_motion_object(s32, s32, s32);
extern void populate_object_resource_match_indices(void *, s32, s32);
extern void func_001CA8F0(s32);
void FUN_0029e610(u8 *s5) {
    u8 *s0;
    u8 *s4;
    s32 s3;
    u8 *s2;
    u8 *s1;
    s32 a;

    if (s5 == 0 || *(s8 *)(s5 + 0x2B9) != 0) {
        return;
    }
    a = *(s32 *)s5;
    if (a != 0) {
        s4 = *(u8 **)(*(s32 *)a + 0x4C);
        func_001CA8F0(a);
    } else {
        s0 = *(u8 **)(s5 + 0x2B0);
        if (s0 != 0) {
            *(s32 *)(s5 + 0x2B0) = *(s32 *)(s0 + 0x40);
            *(s32 *)(s5 + 0x2A4) = *(s32 *)(*(s32 *)(s0 + 0x40) + 0x50);
            dispatch_registered_resource_format(*(s32 *)(s5 + 0x2A4));
            *(s32 *)(s0 + 0x40) = 0;
            release_file_request(s0, 0);
            *(s32 *)(s5 + 0x2AC) = initialize_resource_descriptor(*(s32 *)(s5 + 0x2A4), 0);
            s4 = create_motion_object(*(s32 *)(s5 + 0x2AC), 2, 0);
        }
        s0 = *(u8 **)(s5 + 0x2B4);
        if (s0 != 0) {
            *(s32 *)(s5 + 0x2B4) = *(s32 *)(s0 + 0x40);
            *(s32 *)(s5 + 0x2A8) = *(s32 *)(*(s32 *)(s0 + 0x40) + 0x50);
            dispatch_registered_resource_format(*(s32 *)(s5 + 0x2A8));
            *(s32 *)(s0 + 0x40) = 0;
            release_file_request(s0, 0);
        }
    }
    s3 = 0;
    s2 = s5;
    s1 = s4;
    for (; s3 < 2; s3++) {
        s0 = *(u8 **)(s2 + 0x294);
        if (s0 != 0) {
            *(s32 *)(s2 + 0x294) = *(s32 *)(s0 + 0x40);
            *(s32 *)(s2 + 0x288) = *(s32 *)(*(s32 *)(s0 + 0x40) + 0x50);
            dispatch_registered_resource_format(*(s32 *)(s2 + 0x288));
            *(s32 *)(s0 + 0x40) = 0;
            release_file_request(s0, 0);
            *(s32 *)(s1 + 0x498) = 0;
            populate_object_resource_match_indices(s4, s3 + 0xB, *(s32 *)(s2 + 0x288));
        }
        s2 += 4;
        s1 += 4;
    }
    s0 = *(u8 **)(s5 + 0x29C);
    if (s0 != 0) {
        *(s32 *)(s5 + 0x29C) = *(s32 *)(s0 + 0x40);
        *(s32 *)(s5 + 0x290) = *(s32 *)(*(s32 *)(s0 + 0x40) + 0x50);
        dispatch_registered_resource_format(*(s32 *)(s5 + 0x290));
        *(s32 *)(s0 + 0x40) = 0;
        release_file_request(s0, 0);
    }
    *(u8 **)(s5 + 0x260) = s4;
    *(s32 *)(s5 + 0x264) = 0;
    *(s8 *)(s5 + 0x2B9) = 1;
}
