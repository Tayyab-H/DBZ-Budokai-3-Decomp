/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2E9BF0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed short s16;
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
extern Task *D_00470950;
extern Obj *D_004705E0;
extern Obj *D_004705E4;
extern Obj *D_004705E8;
extern Obj *D_004705EC;
extern void release_file_request(Obj *, s32);
void FUN_002e9de0(void);
void FUN_002e9f70(void) {
    Task *t;

    if (D_004705E0->f4 == 3 && D_004705E4->f4 == 3 && D_004705E8->f4 == 3 && D_004705EC->f4 == 3) {
        release_file_request(D_004705E0, 0);
        D_004705E0 = NULL;
        D_00470950->step = 0;
        t = D_00470950;
        TASK_SETFUNC(t, FUN_002e9de0);
    }
}
