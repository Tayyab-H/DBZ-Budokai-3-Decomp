/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2FAFF0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct Ent2FAFF0 {
    s32 f0;
    s8 f4;
    char pad5[0x7];
    f32 fC;
    f32 f10;
} Ent2FAFF0;
typedef struct Task2FAFF0 {
    char pad0[0x1C];
    void (*f1C)(struct Task2FAFF0 *);
    char pad20[0x10];
    s32 f30;
    s32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    s32 f44;
    Ent2FAFF0 *f48;
} Task2FAFF0;
typedef struct Vec4_2FAFF0 {
    f32 x, y, z, w;
} Vec4_2FAFF0;
typedef struct Pv28 {
    f32 f0, f4, f8, fC, f10, f14, f18;
} Pv28;
typedef struct V16_2FAFF0 {
    s32 v[4];
} __attribute__((aligned(16))) V16_2FAFF0;
extern s16 D_0046B5B0[];
extern Pv28 D_00455920[];
extern f32 D_0046FD80;
extern u8 D_003F0800[];
extern void func_0013B0B0(void *);
extern void func_00131B90(void *);
extern void func_00131F00(void *, f32, f32);
extern void func_00132DF0(s32);
extern void func_00133D10(s32);
extern void func_0029D6C0(void *);
extern void func_0029D740(void *);
extern void func_0029D8B0(s32, s32);
extern void func_0013BC00(f32, f32, f32);
extern void func_0029DB00(void *, f32);
extern void func_0013B110(s32);
extern void func_00133B50(s32, s32);
void FUN_002faff0(Task2FAFF0 *t) {
    V16_2FAFF0 buf[6];

    if (!t) {
        return;
    }
    func_0013B0B0(D_003F0800);
    func_00131B90(buf);
    func_00131F00(buf, 0.0f, 0.0f);
    func_00132DF0(0);
    func_00133D10(0);
    {
        Pv28 *s1 = &D_00455920[D_0046B5B0[*(s32 *)(*(char **)t + 0xC)]];
        Vec4_2FAFF0 vec = {0};
        Vec4_2FAFF0 v2;

        vec.x = s1->f10;
        vec.y = s1->f14;
        vec.z = s1->f18;
        func_0029D6C0(&vec);
        v2.x = 0.0f;
        v2.y = 0.0f;
        v2.z = 1.0f;
        v2.w = 1.0f;
        func_0029D740(&v2);
        D_0046FD80 = s1->fC;
        func_0029D8B0(-1, 4);
        func_0013BC00(0.0f, 0.0f, D_00455920[D_0046B5B0[*(s32 *)(*(char **)t + 0xC)]].f8);
        func_0029DB00(t, 1.0f);
        func_0013B110(1);
        func_00133B50(0, 0);
    }
}
