/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2E9BF0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#define TASK_SETFUNC(t, f) ((t)->func = ((f) == NULL) ? NULL : (f))
typedef void (*TaskFunc)(void);
typedef struct Task {
    char pad0[0x1C];
    TaskFunc func;
    char pad20[0x10];
    s32 step;
} Task;
typedef struct Obj {
    char pad0[4];
    s16 f4;
    char pad6[0x42];
    s32 f48;
    char pad4C[8];
    s32 f54;
} Obj;
typedef s32 IVECTOR[4] __attribute__((aligned(16)));
typedef struct ObjArg5 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} ObjArg5;
extern Task *D_00470950;
extern s8 D_00470954;
extern Obj *D_004705E4;
extern Obj *D_004705E8;
extern Obj *D_004705EC;
extern s32 D_00470328;
extern s32 D_00492FC0[];
extern s32 D_00493078[];
extern u16 D_00492FCC[];
extern u16 D_00493084[];
extern void FUN_001439c0(ObjArg5 *);
extern void FUN_00143870(s32 *);
extern void func_00143B50(s32, s32);
extern void release_file_request(Obj *, s32);
void FUN_002e9d80(void);
void FUN_002e9de0(void) {
    s32 *step = &D_00470950->step;
    Task *t;

    switch (*step) {
    case 0: {
        ObjArg5 a5;

        a5.f0 = 0;
        a5.f8 = D_004705E4->f48;
        a5.f10 = D_004705E4->f54;
        a5.f4 = D_004705E8->f48;
        a5.fC = D_004705E8->f54;
        FUN_001439c0(&a5);
        (*step)++;
        break;
    }
    case 1:
        if (D_00470328 == 0) {
            IVECTOR a3;

            a3[0] = 0;
            a3[1] = D_004705EC->f48;
            a3[2] = D_004705EC->f54;
            FUN_00143870(a3);
            (*step)++;
        }
        break;
    case 2:
        if (D_00470328 == 0) {
            func_00143B50(9, 0);
            release_file_request(D_004705E4, 0);
            release_file_request(D_004705E8, 0);
            release_file_request(D_004705EC, 0);
            D_004705E4 = NULL;
            D_004705E8 = NULL;
            D_004705EC = NULL;
            (*step)++;
    case 3:
            if (D_00492FC0[0] != 2 && D_00493078[0] != 2) {
                if (((D_00492FCC[0] | D_00493084[0]) & 0x5000) == 0x5000) {
                    D_00470954 = 1;
                }
                t = D_00470950;
                TASK_SETFUNC(t, FUN_002e9d80);
            }
        }
        break;
    }
}
