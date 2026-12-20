/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_21B130.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
void func_00228430(s32);
void func_002284D0(s32);
extern s32 D_00470704;
extern s32 D_0047070C;
extern s32 D_00470708;
extern s32 D_00470238;
void set_resource_translation_context(s32, s32);
extern void func_00228410();
extern u8 *D_0046FDFC;
void func_0021B760(void);
void func_0021B7A0(u8 *obj);
void func_0021B810(void);
void func_0021B870(void);
void func_0021B940(void);
void func_0021B9A0(void);
extern u8 D_0046A4E8[];
extern u8 D_0046A4F8[];
extern u8 D_0046A508[];
extern u8 D_0046A518[];
extern u8 D_0046A528[];
s32 register_tcb(void (*)(void), void (*)(void), s32, s32, s32, void *);
s32 func_0022D860(s32, f32);
void func_0021BA60(void);
void func_002E97E0(void);
void FUN_0021cad0(void) {
    u8 *s0 = D_0046FDFC;
    u8 *s2 = s0 + 0xDF0;
    s32 v;
    s32 e;

    if (*(s32 *)(s0 + 0xEE0) == 0) {
        if (*(s16 *)(s0 + 0xDF0) == 6) {
            *(s32 *)(s0 + 0xEE0) = register_tcb(func_0021B9A0, func_0021B940, 0x5400, 0x1000, 0x2000002, D_0046A4E8);
        } else {
            *(s32 *)(s0 + 0xEE0) = register_tcb(func_0021BA60, 0, 0x5400, 0x1000, 0x2000002, D_0046A4F8);
        }
    }
    if (*(s32 *)(s0 + 0xEE4) == 0) {
        *(s32 *)(s0 + 0xEE4) = register_tcb(func_0021B870, 0, 0x3A00, 0x1000, 0x2000008, D_0046A508);
    }
    if (*(s32 *)(s0 + 0xEE8) == 0) {
        if (*(s16 *)(s0 + 0xDF0) == 6) {
            *(s32 *)(s0 + 0xEE8) = register_tcb((void (*)(void))func_0021B7A0, 0, 0x3A80, 0x1000, 0x2000008, D_0046A518);
            e = *(s32 *)(s0 + 0xE64);
            v = *(s32 *)(s0 + 0xEE8) + 0x30;
            D_00470704 = e;
            D_0047070C = 0x4001000;
            D_00470708 = 0;
            set_resource_translation_context(e, 0x4001000);
            D_00470238 = 0;
            func_00228430(0);
            func_002284D0(0);
            *(s32 *)v = func_0022D860(*(s32 *)(*(s32 *)(*(s32 *)(s0 + 0xE6C) + 0x14)), 0.0f);
            *(s32 *)(v + 4) = func_0022D860(*(s32 *)(*(s32 *)(*(s32 *)(s0 + 0xE6C) + 0x14) + 4), 0.0f);
            func_00228410();
        } else {
            *(s32 *)(s0 + 0xEE8) = register_tcb(func_0021B810, 0, 0x3A80, 0x1000, 0x2000008, D_0046A518);
        }
    }
    if (*(s32 *)(s0 + 0xEEC) == 0) {
        *(s32 *)(s0 + 0xEEC) = register_tcb(func_0021B760, 0, 0x3AF0, 0x1000, 0x2000008, D_0046A528);
    }
    if (*(s16 *)s2 == 4) {
        func_002E97E0();
    }
}
