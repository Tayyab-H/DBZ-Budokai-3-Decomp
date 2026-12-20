/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/btb_draw.c;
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
typedef struct BtbObj BtbObj;
struct BtbObj {
    char pad0[0x10];
    s32 f10;
    char pad14[0x10];
    BtbObj *next;
    BtbObj *prev;
    char pad2C[0x0C];
    s32 f38;
};
void func_001F2350(char *a0);
void FUN_001f24b0(BtbObj *o);
extern char *D_0051CD0C[];
extern char *func_001A50F0(char *, s32);
extern char *func_00209540(char *, s32, s32);
extern void *func_001F5FD0(u32, char *, s32, void *, void *);
extern void *initialize_resource_descriptor(void *, s32);
extern void func_00209A90(void *, void *);
void *func_001F5FD0(u32 p0, char *p1, s32 p2, void *p3, void *p4);
typedef struct { u8 b[16]; } __attribute__((aligned(16))) BtbVec16;
extern BtbVec16 D_0044B510;
extern char D_004698A8[];
extern void func_001F2350();
extern void FUN_001f24b0();
void register_planet_callback_record(s32 p) {
    BtbVec16 tmp;
    char *r;
    s32 *s0;
    s32 s2;

    r = func_001F5FD0(0x85000000, D_004698A8, 0, (void *)func_001F2350, (void *)FUN_001f24b0);
    *(s32 *)(r + 0x20) = *(s32 *)(r + 0x20) & -0x401;
    *(s32 *)(r + 0x20) = *(s32 *)(r + 0x20) | 0x400;
    s0 = (s32 *)(r + 0x30);
    s2 = (s32)D_0051CD0C[0];
    s0[1] = (s32)func_001A50F0((void *)s2, 0x7D);
    s0[0] = (s32)initialize_resource_descriptor(func_001A50F0((void *)s2, 0x7C), 0);
    s0[2] = (s32)func_00209540(func_001A50F0((void *)s2, p + 0x6E), 0x2000001, 0);
    tmp = D_0044B510;
    func_00209A90((void *)s0[2], &tmp);
}
