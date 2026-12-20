/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/story/evt_scrp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef MENU_MENU_H
#define MENU_MENU_H
typedef struct TaskData {
    void *work;      
    s32 wait;        
} TaskData;
typedef struct Task {
    char name[16];               
    s32 f10;                     
    s32 f14;                     
    s32 prio;                    
    void (*func)(struct Task *);   
    void (*func2)(struct Task *);  
    struct Task *prev;           
    struct Task *next;           
    s32 f2C;                     
    TaskData data;               
} Task;
typedef void (*TaskFunc)(Task *);
#define TASK_SET_FUNC(t, f) ((t)->func = ((f) == NULL) ? NULL : (f))
#endif
extern s32 *D_004708D0;
extern void FUN_00284380();
extern void FUN_00284130(void);
extern s32 func_002A1020(s32);
void FUN_002a1690(s32 *a0);
typedef struct EvtV4 {
    f32 x, y, z, w;
} EvtV4;
extern f32 func_002B06A0(void);
extern void func_002A1510(s32);
void FUN_002a1700(u8 *arg0) {
    u8 *w = (u8 *)D_004708D0;
    EvtV4 c;

    c.x = 1.0f;
    c.y = 1.0f;
    c.z = 1.0f;
    c.w = 1.0f;
    ((f32 *)&c)[3] = *(f32 *)(w + 0x5C) / *(f32 *)(w + 0x60);
    *(f32 *)(w + 0x5C) = *(f32 *)(w + 0x5C) - func_002B06A0();
    func_002A1510((s32)&c);
    FUN_00284380();
    FUN_00284130();
    if (*(f32 *)(w + 0x5C) < 0.0f || func_002A1020(4) == 0) {
        TASK_SET_FUNC((Task *)arg0, (TaskFunc)FUN_002a1690);
    }
}
