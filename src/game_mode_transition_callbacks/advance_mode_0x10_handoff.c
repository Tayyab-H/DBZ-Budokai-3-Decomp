/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/btb_draw.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#define TASK_SETFUNC(t, f) ((t)->func = ((f) == NULL) ? NULL : (f))
typedef struct Task Task;
typedef void (*TaskFunc)(Task *);
struct Task {
    char pad0[0x1C];
    TaskFunc func;
};
extern void func_002C3E40(void);
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern s8 D_004B4B40[];
extern s8 D_004B4B41[];
extern s32 D_004705F8;
extern s32 D_004705FC;
extern s32 D_00470600;
extern s32 D_00470604;
extern void func_001EA740(s32);
extern void dispatch_game_mode_5_transition_callback(Task *);
extern void follow_mode_0x11_request(Task *);
void follow_mode_0x11_request(Task *t);
void advance_mode_0x10_handoff(Task *t) {
    s32 v;
    s32 a0;
    s32 a1;

    if (D_004B4BB1[0] != 0) {
        func_001EA740(D_004B4BB2[0]);
        v = 1;
    } else {
        v = 0;
    }
    if (v == 0) {
        if (D_004705F8 != 0) {
            a1 = D_00470600;
            a0 = D_00470604;
            D_004705F8 = 0;
            D_004705FC = 0;
            D_004B4B40[0] = a1;
            D_00470600 = a0;
            D_00470604 = -1;
            switch (D_004B4B40[0]) {
            case 5:
                D_004B4B41[0] = 0;
                TASK_SETFUNC(t, dispatch_game_mode_5_transition_callback);
                break;
            case 0x11:
                TASK_SETFUNC(t, follow_mode_0x11_request);
                break;
            }
            func_002C3E40();
        }
    }
}
