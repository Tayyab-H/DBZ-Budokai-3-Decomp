/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_21D260.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long s64;      /* 64-bit on the EE with Metrowerks (long is 64 bits wide) */
typedef unsigned long u64;
typedef float f32;

#ifndef NULL
#define NULL ((void *)0)
#endif

#endif

#define INCLUDE_ASM(FOLDER, NAME)
#define INCLUDE_RODATA(FOLDER, NAME)
#define INCLUDE_PAD(BYTES)
#define SYSCALL_STUB(NAME, NUM)


#endif


typedef struct Task21D260 {
    char pad0[0x30];
    s32 f30;
} Task21D260;

typedef struct Work21D260 {
    char pad0[0xE30];
    s32 fE30;
    char padE34[0xBC];
    Task21D260 *fEF0;
} Work21D260;

extern Work21D260 *D_0046FDFC;
extern s32 D_0058BAE0[];
extern void retire_tcb_record(s32);
extern void func_0022D4B0(s32, s32);
extern char D_0058BB30[];
extern s8 D_0058BB36[];
extern s32 D_0058BB38[];
extern f32 D_00470710;
extern void FUN_00224680(void *);
extern void func_00224BB0(void *);
extern s32 func_002249B0(void);
extern char *D_00470570;
extern void func_00223660();
extern void func_00224F90(void);

typedef struct Sub2_21D260 {
    s32 f0;
    char pad4[0x18];
    f32 f1C;
    f32 f20;
} Sub2_21D260;

typedef struct Task2_21D260 {
    char pad0[0x1C];
    void (*f1C)(void);
    char pad20[0x10];
    s32 f30;
    char pad34[0x18];
    f32 f4C;
    f32 f50;
} Task2_21D260;

typedef struct Sub4_21D260 {
    s32 f0;
    s32 f4;
    s16 f8;
    s16 fA;
    char padC[0x10];
    f32 f1C;
    f32 f20;
    char pad24[0x4];
    s32 f28;
    f32 f2C;
} Sub4_21D260;

INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_0021D260);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_0021D6C0);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_0021DCF0);
extern s32 D_00470704;
extern s32 D_0047070C;
extern s32 D_00470708;
extern s32 D_00470238;
extern void set_resource_translation_context(s32, s32);
extern void func_00228430(s32);
extern void func_00228410(void);
extern void func_0022C430(f32, s32);
extern void func_0022B900(s32, f32, void *);
extern void func_0022C6B0(void *);
void func_0021E250(char *p);
void func_0021E420(char *p);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_0021E740);
typedef struct V16_21D260 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) V16_21D260;

extern V16_21D260 D_0044FA50;
extern f32 D_0044F768[];
extern s32 D_0058BB40[];
extern void func_002CFC50(void);
extern void func_0021D6C0(s32, f32, f32);
extern void func_0021F740(void *);
extern void func_0021DCF0(void *);
extern void func_0021E740(void *);
extern void func_00139620(s32, void *, s32, s32, s32, f32);

static inline void spawn_v(V16_21D260 *v, f32 scale);

void func_0021F0E0(Task2_21D260 *o);
extern f32 D_0044F760[];

void func_0021F3A0(o)
Task2_21D260 *o;
{
    Work21D260 *bs;
    f32 *d;
    Sub4_21D260 *s;
    f32 f21;
    f32 f20;
    f32 f22;
    f32 f;
    V16_21D260 v1;
    V16_21D260 v2;
    V16_21D260 v3;
    V16_21D260 v4;
    V16_21D260 v5;

    s = (Sub4_21D260 *)o->f30;
    d = D_0044F760;
    bs = D_0046FDFC;
    if (*(s8 *)((char *)D_00470570 + 0x8975) == 1) {
        func_002CFC50();
    }
    if (D_0058BB38[0] == 0) {
        if (!(s->f20 < 18000.0f)) {
            f = (s->f20 - 18000.0f) / 8.0f;
            v1 = D_0044FA50;
            if (f < 0.0f) {
                f = 0.0f;
            }
            if (f > 1.0f) {
                f = 1.0f;
            }
            v1.w *= f;
            func_00139620(0x902, &v1, -1, 0x44, 0, 0.0f);
        }
        return;
    }
    f20 = 340.0f;
    f21 = d[2];
    switch (s->f4) {
    case 1:
        if (!(bs->fE30 & 2)) {
            spawn_v(&v2, 1.0f);
        }
        func_0021D6C0(0, f21, 340.0f);
        func_0021F740(s);
        if (bs->fE30 & 2) {
            spawn_v(&v3, 1.0f);
            func_00224480(s);
        }
        break;
    default:
        if (s->f4 == 0) {
            f22 = s->f1C / 8.0f;
        } else {
            f22 = (8.0f - s->f1C) / 8.0f;
        }
        if (!(bs->fE30 & 2)) {
            f = f22;
            v4 = D_0044FA50;
            if (f < 0.0f) {
                f = 0.0f;
            }
            if (f > 1.0f) {
                f = 1.0f;
            }
            v4.w *= f;
            func_00139620(0x902, &v4, -1, 0x44, 0, 0.0f);
        }
        f21 *= f22;
        f20 *= f22;
        func_0021D6C0(0, f21, f20);
        break;
    }
    if (!(s->f20 < 18000.0f)) {
        f = (s->f20 - 18000.0f) / 8.0f;
        v5 = D_0044FA50;
        if (f < 0.0f) {
            f = 0.0f;
        }
        if (f > 1.0f) {
            f = 1.0f;
        }
        v5.w *= f;
        func_00139620(0x902, &v5, -1, 0x44, 0, 0.0f);
    }
}
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_0021F740);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_00221110);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_002214B0);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_00221950);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_00221E10);
extern void func_00222BF0(void);
extern void func_0021F3A0(void);
void func_00222280(Task2_21D260 *o);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_00222440);
typedef struct Sub3_21D260 {
    s32 f0;
    s32 f4;
    char pad8[0x14];
    f32 f1C;
    f32 f20;
    char pad24[0x4];
    s32 f28;
    f32 f2C;
} Sub3_21D260;
extern void func_00222440(void);
void func_002228F0(Task2_21D260 *o);
void func_00222A90(u8 *arg0);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_00222BF0);
extern void *FUN_0021c620(s32);
extern s32 func_0021C2E0(s32);
extern void FUN_00224680(void *);
extern void func_00224BB0(void *);
extern s32 func_002249B0(void);
extern void func_002228F0(Task2_21D260 *);
extern void func_0021F0E0();
extern void func_00222BF0(void);
extern f32 D_00470710;
extern char D_0058BB30[];
extern s8 D_0058BB36[];
extern s32 D_0058BB38[];

typedef struct Sub_223660 {
    s32 f0;
    s32 f4;
    s16 f8;
    s16 fA;
    char padC[0x8];
    s32 f14;
    char pad18[0x4];
    f32 f1C;
    f32 f20;
    char pad24[0x4];
    s32 f28;
    f32 f2C;
    s32 f30;
    s32 f34;
} Sub_223660;

void func_00223660(Task2_21D260 *o);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_002238B0);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_00223DA0);
#if 0
// differs: 2 instructions short (0x1F8 vs 0x200): the original keeps the buffer address in t0 (addiu t0,sp,0x40) and stores through it; the 0x3F000000 stores are scheduled late; a1==1 block layout
extern s32 D_0058BB3C[];
extern s32 D_00470704;
extern s32 D_0047070C;
extern s32 D_00470708;
extern s32 D_00470238;
extern void memset_001258f8(void *, s32, s32);
extern char *func_0021C660(s32);
extern void set_resource_translation_context(s32, s32);
extern void func_00228430(s32);
extern void func_00228410(void);
extern void func_0022B900(s32, f32, void *);
extern void func_0021D6C0(s32, f32, f32);
extern void func_0022C6B0(void *);
void func_00224480(char *p);
#endif
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_00224480);
extern void FUN_00143f20(s32, s32, f32);
extern void FUN_00143d60(s32, s32, s32, s32);
extern f32 D_004E0614[];
extern s32 D_0058BB3C[];
extern s32 func_0021C360(s32);
extern u8 *func_0021C3E0(s32);
extern u8 D_00492FC0[];

void FUN_00224680(void *arg) {
    Work21D260 *bs = D_0046FDFC;
    Sub4_21D260 *s = (Sub4_21D260 *)arg;
    s32 slot;
    s32 found;
    s32 i;
    u8 *p;
    s16 a2;

    if (*(s16 *)((char *)bs + 0xE46) != 0) {
        bs->fE30 &= ~2;
        return;
    }
    memset_001258f8(D_0058BB30, 0, 8);
    slot = *(s16 *)((char *)bs + 0xE40);
    if (slot != -1) {
        if (*(s32 *)(D_00492FC0 + slot * 184) == 3) {
            if (!(bs->fE30 & 2)) {
                return;
            }
            if (s->f28 == 2) {
                return;
            }
            s->f28 = 2;
            s->f2C = 0.0f;
            FUN_00143f20(0, 0, D_004E0614[0]);
            if (D_004E0614[0] <= 0.0f) {
                return;
            }
            FUN_00143d60(0, 0, 0x16, 0);
            return;
        }
        if (!(bs->fE30 & 2)) {
            s->f28 = 0;
            s->f2C = 0.0f;
            FUN_00143f20(0, 0, D_004E0614[0]);
            if (!(D_004E0614[0] <= 0.0f)) {
                FUN_00143d60(0, 0, 0x15, 0);
            }
        }
        D_0058BB3C[0] = func_0021C360(*(s16 *)((char *)bs + 0xE42));
        D_0058BB38[0] = 1;
        bs->fE30 |= 2;
        return;
    }

    found = 0;
    for (i = 0; i < *(s32 *)((char *)D_00470570 + 0x88D8); i++) {
        p = func_0021C3E0(i);
        a2 = *(s16 *)(p + 0x1A);
        if (a2 != -1 && *(s32 *)(D_00492FC0 + a2 * 184) != 3) {
            if (!found) {
                D_0058BB3C[0] = i;
            }
            found = 1;
        }
    }
    if (!found) {
        if (!(bs->fE30 & 2)) {
            return;
        }
        if (s->f28 == 2) {
            return;
        }
        s->f28 = 2;
        s->f2C = 0.0f;
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (D_004E0614[0] <= 0.0f) {
            return;
        }
        FUN_00143d60(0, 0, 0x16, 0);
        return;
    }
    if (!(bs->fE30 & 2)) {
        s->f28 = 0;
        s->f2C = 0.0f;
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f)) {
            FUN_00143d60(0, 0, 0x15, 0);
        }
    }
    D_0058BB38[0] = 1;
    bs->fE30 |= 2;
}
extern u8 *func_0021C3E0(s32);
extern u8 D_00492FC0[];
extern u8 D_00492FD2[];
extern u8 D_0058BB34[];
s32 func_002249B0(void);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_00224BB0);
void func_00224F90(void);
INCLUDE_ASM("asm/nonmatchings/unk/unk_21D260", func_00225020);
